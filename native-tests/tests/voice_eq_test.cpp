#include <gtest/gtest.h>

#include <cmath>

#include "dsp/Constants.h"
#include "dsp/VoiceEq.h"

namespace cadence {

namespace {

// Gain in dB for a sine of the given frequency, measured over the second half of one second.
double gainDb(double hz) {
  VoiceEq eq;
  double in = 0.0;
  double out = 0.0;
  for (int i = 0; i < kSampleRate; ++i) {
    const float x = static_cast<float>(std::sin(2.0 * 3.14159265358979 * hz * i / kSampleRate));
    const float y = eq.process(x);
    if (i >= kSampleRate / 2) {
      in += static_cast<double>(x) * x;
      out += static_cast<double>(y) * y;
    }
  }
  return 10.0 * std::log10(out / in);
}

}  // namespace

TEST(VoiceEq, CutsLowBand) {
  EXPECT_NEAR(gainDb(300.0), -3.0, 0.5);
}

TEST(VoiceEq, BoostsPresenceBand) {
  EXPECT_NEAR(gainDb(3000.0), 3.0, 0.5);
}

TEST(VoiceEq, ResetThenSilenceGivesZero) {
  VoiceEq eq;
  for (int i = 0; i < 1000; ++i) eq.process(0.5f);
  eq.reset();
  EXPECT_EQ(eq.process(0.0f), 0.0f);
}

}  // namespace cadence
