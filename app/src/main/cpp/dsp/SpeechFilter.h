#pragma once

#include "Biquad.h"
#include "Constants.h"

namespace cadence {

// Speech-band filter for the played voice (DESIGN.md section 34): a second-order high-pass
// removes hum and rumble, a second-order low-pass removes hiss above the speech band.
// Not thread-safe: use from the audio callback only.
class SpeechFilter {
 public:
  SpeechFilter() {
    highPass_.set(kVoiceHighPassHz, true);
    lowPass_.set(kVoiceLowPassHz, false);
  }

  void reset() {
    highPass_.reset();
    lowPass_.reset();
  }

  float process(float x) { return lowPass_.process(highPass_.process(x)); }

 private:
  Biquad highPass_;
  Biquad lowPass_;
};

}  // namespace cadence
