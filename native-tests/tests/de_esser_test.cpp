#include <gtest/gtest.h>

#include <cmath>

#include "dsp/Constants.h"
#include "dsp/DeEsser.h"

namespace cadence {

namespace {

// Gain in dB for a sine at the given peak level in dBFS, measured over the second half of one second.
double gainDb(double hz, double peakDbfs) {
  DeEsser deEsser;
  const double amp = std::pow(10.0, peakDbfs / 20.0);
  double in = 0.0;
  double out = 0.0;
  for (int i = 0; i < kSampleRate; ++i) {
    const float x = static_cast<float>(amp * std::sin(2.0 * 3.14159265358979 * hz * i / kSampleRate));
    const float y = deEsser.process(x);
    if (i >= kSampleRate / 2) {
      in += static_cast<double>(x) * x;
      out += static_cast<double>(y) * y;
    }
  }
  return 10.0 * std::log10(out / in);
}

}  // namespace

TEST(DeEsser, LeavesLowFrequencyUnchanged) {
  EXPECT_NEAR(gainDb(1000.0, -20.0), 0.0, 0.5);
}

TEST(DeEsser, ReducesLoudSibilance) {
  // The high band is cut by the full 8 dB; the rest of the tone in the low band leaves about 6.5 dB.
  EXPECT_NEAR(gainDb(7000.0, -10.0), -6.5, 1.0);
}

TEST(DeEsser, ResetThenSilenceGivesZero) {
  DeEsser deEsser;
  for (int i = 0; i < 1000; ++i) deEsser.process(0.5f);
  deEsser.reset();
  EXPECT_EQ(deEsser.process(0.0f), 0.0f);
}

}  // namespace cadence
