// Power cut alarm: Seeed XIAO nRF52840 + Wio-SX1262 + a buzzer. A USB phone charger is plugged into
// the XIAO's own USB socket. The chip feels whether the charger gives 5 V: if not, the power is off.
// The same charger keeps the battery full. Sleeping, radio, LoRaWAN and settings are in
// sensor_node.h, which every sensor product shares.
#include "power_watch.h"
#include "sensor_node.h"

constexpr uint8_t PIN_BUZZER = D6;  // signal pin of the buzzer board

power::Watch watch;
power::Beeper beeper;
bool measuredOn = false, measuredCut = false;  // what the report that is on its way says
bool toldOn = false, toldCut = false;          // what the last report that arrived said

bool chargerGives5V() { return NRF_POWER->USBREGSTATUS & POWER_USBREGSTATUS_VBUSDETECT_Msk; }

void beep(int times, uint32_t ms) {
  for (int i = 0; i < times; i++) {
    if (i > 0) delay(150);
    digitalWrite(PIN_BUZZER, BUZZER_ON);
    delay(ms);
    digitalWrite(PIN_BUZZER, !BUZZER_ON);
  }
}

void look() {
  const uint32_t now = millis();
  watch.look(chargerGives5V(), now, setting(sensorlink::kAlarmDelayMin) * power::kMinute);
  const power::Sound sound = beeper.next(watch.cutNow(), now);
  if (sound == power::Sound::kNone) return;
  // Now the receiver may be starting up again, so don't go on waiting ten minutes between tries.
  if (sound == power::Sound::kBack) failuresInARow = 0;
  if (!setting(sensorlink::kBuzzer) || (!watch.on() && readBatteryMv() < BATTERY_STOP_MV)) return;
  if (sound == power::Sound::kCut) beep(3, 200);
  if (sound == power::Sound::kStillOff) beep(1, 80);
  if (sound == power::Sound::kBack) beep(1, 800);
}

// A LoRaWAN gateway does not say whether it heard a report, and in a cut it may be off as well. So
// over LoRaWAN the cut is told once more when the gateway has had time to start.
bool gatewayIsBack() { return watch.backFor(millis()) >= power::kGatewayStart; }

// ---------- What sensor_node.h asks for ----------

void prepareSensor() {
  digitalWrite(PIN_BUZZER, !BUZZER_ON);
  pinMode(PIN_BUZZER, OUTPUT);
  beep(1, 60);  // the buzzer works
}

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  look();
  if (watch.cut() != toldCut) return true;
  // Off is told together with the cut, so that a flicker does not cost a report.
  if (watch.on() && !toldOn) return true;
  return watch.untold() && settings.link == kLorawan && gatewayIsBack();
}

void measure(sensorlink::Report& report, float) {
  look();
  measuredOn = watch.on();
  measuredCut = watch.cut();
  report.values.add(sensorlink::kMainsOn, measuredOn);
  report.values.add(sensorlink::kPowerCut, measuredCut);
  if (watch.hasOutage()) report.values.add(sensorlink::kOutageMinutes, watch.outageMinutes(millis()));
}

void reported(bool delivered) {
  if (!delivered) return;
  toldOn = measuredOn;
  toldCut = measuredCut;
  if (measuredCut && (settings.link == kHomeReceiver || gatewayIsBack())) watch.told();
}

void setup() { beginNode(); }
void loop() { runNode(); }
