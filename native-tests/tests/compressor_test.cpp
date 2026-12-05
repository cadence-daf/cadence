#include <gtest/gtest.h>

#include <cmath>

#include "dsp/Compressor.h"
#include "dsp/Constants.h"

namespace cadence {

namespace {

// Gain in dB for a sine at the given peak level in dBFS, measured over the second half of one second.
double gainDb(double hz, double peakDbfs) {
  Compressor compressor;
  const double amp = std::pow(10.0, peakDbfs / 20.0);
  double in = 0.0;
  double out = 0.0;
  for (int i = 0; i < kSampleRate; ++i) {
    const float x = static_cast<float>(amp * std::sin(2.0 * 3.14159265358979 * hz * i / kSampleRate));
    const float y = compressor.process(x);
    if (i >= kSampleRate / 2) {
      in += static_cast<double>(x) * x;
      out += static_cast<double>(y) * y;
    }
  }
  return 10.0 * std::log10(out / in);
}

}  // namespace

TEST(Compressor, BelowThresholdGetsMakeupGain) {
  EXPECT_NEAR(gainDb(1000.0, -30.0), 4.0, 0.5);
}

TEST(Compressor, LoudSignalGetsLessGain) {
  // Envelope about -6.9 dBFS: -(-6.9 + 20) * (1 - 1/3) + 4 = -4.7 dB.
  EXPECT_NEAR(gainDb(1000.0, -6.0), -4.7, 1.0);
  EXPECT_LT(gainDb(1000.0, -6.0), gainDb(1000.0, -30.0));
}

TEST(Compressor, ResetThenSilenceGivesZero) {
  Compressor compressor;
  for (int i = 0; i < 1000; ++i) compressor.process(0.5f);
  compressor.reset();
  EXPECT_EQ(compressor.process(0.0f), 0.0f);
}

}  // namespace cadence
