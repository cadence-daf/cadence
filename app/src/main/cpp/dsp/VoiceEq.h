#pragma once

#include "Biquad.h"
#include "Constants.h"

namespace cadence {

// Two peaking EQ bands on the played voice (DESIGN.md section 39): a cut at kEqLowHz and a boost
// at kEqHighHz, in series. Not thread-safe: use from the audio callback only.
class VoiceEq {
 public:
  VoiceEq() {
    low_.setPeaking(kEqLowHz, kEqLowDb, kEqQ);
    high_.setPeaking(kEqHighHz, kEqHighDb, kEqQ);
  }

  void reset() {
    low_.reset();
    high_.reset();
  }

  float process(float x) { return high_.process(low_.process(x)); }

 private:
  Biquad low_;
  Biquad high_;
};

}  // namespace cadence
