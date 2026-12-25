// Just enough of Arduino to run the sketch on a computer. Time passes only in delay().
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <string.h>

enum { LOW, HIGH, INPUT, OUTPUT, D6 = 6 };
extern uint32_t fakeMs;
inline uint32_t millis() { return fakeMs; }
inline void delay(uint32_t ms) { fakeMs += ms; }
inline void pinMode(uint8_t, uint8_t) {}
void digitalWrite(uint8_t pin, uint8_t level);

struct FakePower { uint32_t USBREGSTATUS; };
extern FakePower fakePower;
#define NRF_POWER (&fakePower)
#define POWER_USBREGSTATUS_VBUSDETECT_Msk 1UL
