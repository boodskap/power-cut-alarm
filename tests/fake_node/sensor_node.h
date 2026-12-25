// Stands in for the shared sensor_node.h: settings, a battery, and no radio.
#pragma once
#include "Arduino.h"
#include "config.h"
#include "sensor_link.h"

void prepareSensor();
void measure(sensorlink::Report& report, float chipC);
bool reportNow();
void reported(bool delivered);

enum Link : uint8_t { kHomeReceiver = 0, kLorawan = 1 };
struct Settings { uint8_t link; };
extern Settings settings;
extern uint16_t failuresInARow, fakeBatteryMv;
inline uint16_t readBatteryMv() { return fakeBatteryMv; }
extern int32_t fakeBuzzer;
inline int32_t setting(uint8_t code) {
  if (code == sensorlink::kBuzzer) return fakeBuzzer;
  for (const sensorlink::Item& i : PRODUCT_SETTINGS) if (i.code == code) return i.value;
  return 0;
}
inline void beginNode() { prepareSensor(); }
inline void runNode() {}
