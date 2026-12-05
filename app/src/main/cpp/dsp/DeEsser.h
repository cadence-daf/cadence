#pragma once

#include <algorithm>
#include <cmath>

#include "Biquad.h"
#include "Constants.h"
#include "PeakFollower.h"

namespace cadence {

// De-esser on the played voice (DESIGN.md section 39): the band above kDeEsserHz is reduced
// when its level is above kDeEsserThresholdDb. The bands are a fourth-order Linkwitz-Riley
// split (each Butterworth filter twice), so their sum has a flat level when nothing is reduced.
// Not thread-safe: use from the audio callback only.
class DeEsser {
 public:
  DeEsser() {
    for (Biquad& b : low_) b.set(kDeEsserHz, false);
    for (Biquad& b : high_) b.set(kDeEsserHz, true);
  }

  void reset() {
    for (Biquad& b : low_) b.reset();
    for (Biquad& b : high_) b.reset();
    envelope_.reset();
  }

  float process(float x) {
    const float low = low_[1].process(low_[0].process(x));
    const float high = high_[1].process(high_[0].process(x));
    const float levelDb = levelDbOf(envelope_.process(high));
    float gainDb = 0.0f;
    if (levelDb > kDeEsserThresholdDb) {
      gainDb = std::max(-(levelDb - kDeEsserThresholdDb) * (1.0f - 1.0f / kDeEsserRatio),
                        -kDeEsserMaxReductionDb);
    }
    return low + high * std::pow(10.0f, gainDb / 20.0f);
  }

 private:
  Biquad low_[2];
  Biquad high_[2];
  PeakFollower envelope_{kDeEsserAttackMs, kDeEsserReleaseMs};
};

}  // namespace cadence
