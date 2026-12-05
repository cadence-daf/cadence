#pragma once

#include <algorithm>
#include <cmath>

#include "Constants.h"

namespace cadence {

// Peak envelope of |x| with separate attack (rising) and release (falling) times, DESIGN.md section 39.
// Not thread-safe: use from the audio callback only.
class PeakFollower {
 public:
  PeakFollower(float attackMs, float releaseMs)
      : attack_(coeff(attackMs)), release_(coeff(releaseMs)) {}

  void reset() { env_ = 0.0f; }

  float process(float x) {
    const float a = std::fabs(x);
    env_ += (a > env_ ? attack_ : release_) * (a - env_);
    return env_;
  }

 private:
  static float coeff(float ms) { return 1.0f - std::exp(-1.0f / (ms * kSamplesPerMs)); }

  float attack_;
  float release_;
  float env_ = 0.0f;
};

// Envelope level in dBFS, floored at -180 dB so silence never gives -inf.
inline float levelDbOf(float env) { return 20.0f * std::log10(std::max(env, 1e-9f)); }

}  // namespace cadence
