#include "utility/clock.hpp"

#include <gtest/gtest.h>

#include <chrono>

namespace {

using namespace std::chrono_literals;

// Spin until steady time advances by at least min (avoids sleep-based
// flakiness).
void WaitUntilNowAdvances(std::chrono::microseconds delta) {
  const auto start = df::Clock::Now();
  while (df::Clock::Now() - start < delta) {
  }
}

}  // namespace

TEST(Clock, NowIsNonNegative) { EXPECT_GE(df::Clock::Now().count(), 0); }

TEST(Clock, NowIsMonotonic) {
  constexpr std::chrono::microseconds kDelta{1000};
  const auto t0 = df::Clock::Now();
  WaitUntilNowAdvances(kDelta);
  const auto t1 = df::Clock::Now();
  EXPECT_GE(t1, t0);
}

TEST(Clock, NowMatchesSteadyClockRoughly) {
  using std::chrono::duration_cast;
  using std::chrono::microseconds;
  using std::chrono::steady_clock;

  const auto via_clock = df::Clock::Now();
  const auto via_steady =
      duration_cast<microseconds>(steady_clock::now().time_since_epoch());
  const auto delta =
      via_clock > via_steady ? via_clock - via_steady : via_steady - via_clock;
  // Same underlying clock; allow a few ms of scheduling noise between calls.
  EXPECT_LE(delta, 5ms);
}

TEST(Clock, DeltaAfterConstructionIsNonNegative) {
  const df::Clock clock;
  EXPECT_GE(clock.Delta().count(), 0);
}

TEST(Clock, DeltaIsNonDecreasingWithoutUpdate) {
  constexpr std::chrono::microseconds kDelta{1000};
  const df::Clock clock;
  const auto d1 = clock.Delta();
  WaitUntilNowAdvances(kDelta);
  const auto d2 = clock.Delta();
  EXPECT_GE(d2, d1);
}

TEST(Clock, DeltaDoesNotResetBaseline) {
  df::Clock clock;
  WaitUntilNowAdvances(10ms);
  const auto d1 = clock.Delta();
  const auto d2 = clock.Delta();
  EXPECT_GE(d2, d1);
  const auto elapsed = clock.UpdatePreviousTime();
  // If Delta had advanced previous_time_, Update would return near zero.
  EXPECT_GE(elapsed, d2);
}

TEST(Clock, UpdatePreviousTimeReturnsNonNegative) {
  df::Clock clock;
  EXPECT_GE(clock.UpdatePreviousTime().count(), 0);
}

TEST(Clock, UpdatePreviousTimeAdvancesBaseline) {
  df::Clock clock;
  WaitUntilNowAdvances(10ms);
  const auto first = clock.UpdatePreviousTime();
  EXPECT_GE(first.count(), 10);

  // Without waiting, the next interval is a fresh slice since the last update.
  const auto second = clock.UpdatePreviousTime();
  EXPECT_LE(second, first);
}

TEST(Clock, UpdatePreviousTimeResetsDelta) {
  df::Clock clock;
  WaitUntilNowAdvances(10ms);
  const auto elapsed = clock.UpdatePreviousTime();
  ASSERT_GE(elapsed.count(), 10);
  const auto after = clock.Delta();
  EXPECT_LT(after, elapsed);
}
