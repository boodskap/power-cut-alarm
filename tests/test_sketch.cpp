// Runs the sketch itself against a pretend charger, buzzer and radio link: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include <vector>

#include "power_cut_alarm.ino"

uint32_t fakeMs = 0;
FakePower fakePower = {0};
Settings settings = {kHomeReceiver};
uint16_t failuresInARow = 0, fakeBatteryMv = 4000;
int32_t fakeBuzzer = 1;
static int beeps = 0;
void digitalWrite(uint8_t pin, uint8_t level) { beeps += pin == PIN_BUZZER && level == BUZZER_ON; }

static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

struct Told { int on, cut, outage; };
static std::vector<Told> heard;   // what arrived at the receiver or gateway
static bool listening = true;     // whether it has power
static uint32_t roundAt = 0;
static int tries = 0;

static void round() {
  sensorlink::Report r;
  measure(r, 25);
  tries++;
  CHECK(r.values.list[0].code == sensorlink::kMainsOn && r.values.list[1].code == sensorlink::kPowerCut);
  if (listening) heard.push_back({r.values.get(sensorlink::kMainsOn, 9), r.values.get(sensorlink::kPowerCut, 9), r.values.get(sensorlink::kOutageMinutes, -1)});
  // A home receiver answers. A LoRaWAN gateway does not, so the report counts as sent.
  const bool delivered = listening || settings.link == kLorawan;
  failuresInARow = delivered ? 0 : failuresInARow + 1;
  reported(delivered);
  roundAt = millis();
}
// Sleeps, and tries less often when nobody answers, as sensor_node.h does
static void sleepSeconds(uint32_t seconds) {
  const uint32_t start = millis();
  while (millis() - start < seconds * 1000) {
    const uint32_t gap = failuresInARow < 3 ? 5000 : failuresInARow < 10 ? 60000 : 600000;
    if ((reportNow() && millis() - roundAt >= gap) || millis() - roundAt >= 600000) round();
    delay(2000);
  }
}
static void charger(bool on) { fakePower.USBREGSTATUS = on; }
static void forget() { heard.clear(); beeps = tries = 0; }
static bool is(const Told& t, int on, int cut, int outage) { return t.on == on && t.cut == cut && t.outage == outage; }

int main() {
  // On the table, not plugged in yet: no alarm
  setup();
  CHECK(beeps == 1);
  round();
  CHECK(is(heard[0], 0, 0, -1));
  sleepSeconds(3600);
  CHECK(beeps == 1);
  for (const Told& t : heard) CHECK(is(t, 0, 0, -1));
  // Plugged in: told at once
  forget();
  charger(true);
  sleepSeconds(10);
  CHECK(heard.size() == 1 && is(heard[0], 1, 0, -1));

  // A flicker, and a cut shorter than the delay, make no sound and no extra report
  sleepSeconds(300);
  forget();
  charger(false); sleepSeconds(2);
  charger(true); sleepSeconds(20);
  charger(false); sleepSeconds(40);
  charger(true); sleepSeconds(60);
  CHECK(beeps == 0 && heard.empty());

  // A 42-minute cut, with the receiver on a UPS: told after a minute, and when it is over
  sleepSeconds(1200);
  forget();
  charger(false);
  sleepSeconds(56);
  CHECK(beeps == 0);
  sleepSeconds(14);
  CHECK(beeps == 3 && heard.size() == 1 && is(heard[0], 0, 1, 1));
  sleepSeconds(42 * 60 - 70);
  CHECK(beeps == 3 + 4);
  forget();
  charger(true);
  sleepSeconds(16);
  CHECK(beeps == 1 && heard.size() == 1 && is(heard[0], 1, 0, 42));
  // The last cut is shown for a day
  sleepSeconds(23 * 3600);
  CHECK(is(heard.back(), 1, 0, 42));
  sleepSeconds(2 * 3600);
  CHECK(is(heard.back(), 1, 0, -1));

  // The receiver loses its power too, for three hours: it hears of the cut afterwards, once
  forget();
  charger(false); listening = false;
  sleepSeconds(3 * 3600);
  CHECK(beeps == 3 + 6 && heard.empty());
  CHECK(tries < 40);  // it does not empty its battery by calling
  forget();
  charger(true);
  sleepSeconds(40);   // the receiver takes a while to start
  listening = true;
  sleepSeconds(120);
  CHECK(heard.size() == 2 && is(heard[0], 1, 1, 180) && is(heard[1], 1, 0, 180));

  // It comes back for a moment in between: one cut, not two
  sleepSeconds(1200);
  forget();
  charger(false); sleepSeconds(300);
  charger(true); sleepSeconds(6);
  charger(false); sleepSeconds(300);
  charger(true); sleepSeconds(20);
  CHECK(is(heard.back(), 1, 0, 10));
  CHECK(beeps == 3 + 1);  // three, and the long one

  // LoRaWAN, with a gateway that loses its power: told again when it has had time to start
  settings.link = kLorawan;
  sleepSeconds(1200);
  charger(false); listening = false;
  sleepSeconds(1800);
  forget();
  charger(true);
  sleepSeconds(120);
  listening = true;
  sleepSeconds(600);
  int cuts = 0;
  for (const Told& t : heard) cuts += t.cut;
  CHECK(cuts >= 1 && is(heard.back(), 1, 0, 30));
  CHECK(heard.size() <= 3);
  settings.link = kHomeReceiver;

  // Told not to beep, and with an empty battery: silent, but still reported
  sleepSeconds(1200);
  forget();
  fakeBuzzer = 0;
  charger(false); sleepSeconds(120);
  CHECK(beeps == 0 && is(heard.back(), 0, 1, 1));
  charger(true); sleepSeconds(1200);
  fakeBuzzer = 1; fakeBatteryMv = 3200;
  forget();
  charger(false); sleepSeconds(120);
  CHECK(beeps == 0 && !heard.empty());
  charger(true); sleepSeconds(20);
  CHECK(beeps == 1);

  // The clock of the chip starts again at 0 after 49.7 days. A cut across that moment is measured right.
  sleepSeconds(1200);
  fakeMs = 0xFFFFFFFFu - 5 * 60000u; roundAt = fakeMs;
  sleepSeconds(10);
  forget();
  charger(false); sleepSeconds(1200);
  charger(true); sleepSeconds(20);
  CHECK(is(heard.back(), 1, 0, 20));

  std::printf(failures ? "%d checks failed\n" : "Sketch: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
