#pragma once

#include <cmath>

#include "Constants.h"
#include "PeakFollower.h"

namespace cadence {

// Compressor on the played voice (DESIGN.md section 39): above kCompressorThresholdDb the gain
// falls by (level - threshold) * (1 - 1/ratio); kCompressorMakeupDb is always added.
// Not thread-safe: use from the audio callback only.
class Compressor {
 public:
  void reset() { envelope_.reset(); }

  float process(float x) {
    const float levelDb = levelDbOf(envelope_.process(x));
    float gainDb = kCompressorMakeupDb;
    if (levelDb > kCompressorThresholdDb) {
      gainDb -= (levelDb - kCompressorThresholdDb) * (1.0f - 1.0f / kCompressorRatio);
    }
    return x * std::pow(10.0f, gainDb / 20.0f);
  }

 private:
  PeakFollower envelope_{kCompressorAttackMs, kCompressorReleaseMs};
};

}  // namespace cadence
