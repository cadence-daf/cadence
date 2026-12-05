#include <gtest/gtest.h>

#include <cmath>

#include "dsp/Constants.h"
#include "dsp/Expander.h"

namespace cadence {

namespace {

// Gain in dB for a sine at the given peak level in dBFS, measured over the second half of one second.
double gainDb(double hz, double peakDbfs) {
  Expander expander;
  const double amp = std::pow(10.0, peakDbfs / 20.0);
  double in = 0.0;
  double out = 0.0;
  for (int i = 0; i < kSampleRate; ++i) {
    const float x = static_cast<float>(amp * std::sin(2.0 * 3.14159265358979 * hz * i / kSampleRate));
    const float y = expander.process(x);
    if (i >= kSampleRate / 2) {
      in += static_cast<double>(x) * x;
      out += static_cast<double>(y) * y;
    }
  }
  return 10.0 * std::log10(out / in);
}

}  // namespace

TEST(Expander, PassesVoiceAboveThreshold) {
  EXPECT_NEAR(gainDb(1000.0, -20.0), 0.0, 0.5);
}

TEST(Expander, ReducesQuietSignalByTwelveDb) {
  // Level -60 dBFS is 20 dB below the threshold: (-60 - -40) * (2 - 1) = -20 dB, capped at -12 dB.
  EXPECT_NEAR(gainDb(1000.0, -60.0), -12.0, 1.0);
}

TEST(Expander, ResetThenSilenceGivesZero) {
  Expander expander;
  for (int i = 0; i < 1000; ++i) expander.process(0.5f);
  expander.reset();
  EXPECT_EQ(expander.process(0.0f), 0.0f);
}

}  // namespace cadence
