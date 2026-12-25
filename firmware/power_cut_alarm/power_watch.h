// Decides whether the power is there, from whether the USB charger gives its 5 V.
// Plain C++ without Arduino, so that it can be tested on a computer. Times are in milliseconds.
#pragma once
#include <stdint.h>

namespace power {

constexpr uint32_t kMinute = 60000;
constexpr uint32_t kLostFor = 3000;      // gone for this long before it counts as off
constexpr uint32_t kSteadyFor = 10000;   // back for this long before it counts as on: it often flickers
constexpr uint32_t kGatewayStart = 5 * kMinute;  // time a LoRaWAN gateway gets to start after a cut
constexpr uint32_t kShowLast = 24 * 60 * kMinute;  // how long the last cut stays in the reports

class Watch {
 public:
  // Looks at the charger. delayMs: cuts shorter than this are ignored.
  void look(bool charger, uint32_t now, uint32_t delayMs) {
    if (charger) {
      missing_ = false;
      if (on_) {
        if (hasLast_ && now - backSince_ >= kShowLast) hasLast_ = false;
        return;
      }
      if (!steady_) {
        steady_ = true;
        steadySince_ = now;
      }
      if (!seen_ || now - steadySince_ >= kSteadyFor) comeBack();
      return;
    }
    steady_ = false;
    // Until the charger has been seen once, it is not a power cut: the alarm is not plugged in yet.
    if (!seen_) return;
    if (on_) {
      if (!missing_) {
        missing_ = true;
        outSince_ = now;
      }
      if (now - outSince_ < kLostFor) return;
      on_ = false;
      warned_ = false;
    }
    if (!warned_ && now - outSince_ >= delayMs) {
      warned_ = true;
      untold_ = true;
      hasLast_ = true;
    }
  }

  bool on() const { return on_; }
  // A cut that is long enough to warn about is going on now.
  bool cutNow() const { return !on_ && warned_; }
  // What is reported: also yes when the power is back, but nobody has heard of the cut yet.
  bool cut() const { return on_ ? untold_ : warned_; }
  bool untold() const { return untold_; }
  void told() { untold_ = false; }
  uint32_t backFor(uint32_t now) const { return on_ ? now - backSince_ : 0; }

  // The cut that is going on, or the last one for a day.
  bool hasOutage() const { return hasLast_; }
  uint32_t outageMinutes(uint32_t now) const { return (cutNow() ? now - outSince_ : lastMs_) / kMinute; }

 private:
  void comeBack() {
    if (warned_) lastMs_ = steadySince_ - outSince_;
    seen_ = on_ = true;
    warned_ = steady_ = false;
    backSince_ = steadySince_;
  }

  bool seen_ = false, on_ = false;
  bool missing_ = false, steady_ = false;  // on its way to off, and to on
  bool warned_ = false, untold_ = false, hasLast_ = false;
  uint32_t outSince_ = 0, steadySince_ = 0, backSince_ = 0, lastMs_ = 0;
};

enum class Sound { kNone, kCut, kStillOff, kBack };

// When to beep: as the cut is noticed, every ten minutes for its first hour, and when it is over.
class Beeper {
 public:
  Sound next(bool cutNow, uint32_t now) {
    if (cutNow != wasCut_) {
      wasCut_ = cutNow;
      since_ = now;
      reminders_ = 0;
      return cutNow ? Sound::kCut : Sound::kBack;
    }
    if (!cutNow || reminders_ >= 6 || now - since_ < (reminders_ + 1) * 10 * kMinute) return Sound::kNone;
    reminders_++;
    return Sound::kStillOff;
  }

 private:
  bool wasCut_ = false;
  uint32_t since_ = 0, reminders_ = 0;
};

}  // namespace power
