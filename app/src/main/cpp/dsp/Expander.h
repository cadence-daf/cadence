#pragma once

#include <algorithm>
#include <cmath>

#include "Constants.h"
#include "PeakFollower.h"

namespace cadence {

// Downward expander on the played voice (DESIGN.md section 39): below kExpanderThresholdDb the
// gain falls by (level - threshold) * (ratio - 1), at most kExpanderMaxReductionDb.
// Not thread-safe: use from the audio callback only.
class Expander {
 public:
  void reset() { envelope_.reset(); }

  float process(float x) {
    const float levelDb = levelDbOf(envelope_.process(x));
    float gainDb = 0.0f;
    if (levelDb < kExpanderThresholdDb) {
      gainDb = std::max((levelDb - kExpanderThresholdDb) * (kExpanderRatio - 1.0f),
                        -kExpanderMaxReductionDb);
    }
    return x * std::pow(10.0f, gainDb / 20.0f);
  }

 private:
  PeakFollower envelope_{kExpanderAttackMs, kExpanderReleaseMs};
};

}  // namespace cadence
