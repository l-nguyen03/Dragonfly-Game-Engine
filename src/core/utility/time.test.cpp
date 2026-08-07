#include "utility/time.hpp"

#include <gtest/gtest.h>

#include <chrono>
#include <regex>
#include <string>

namespace {

constexpr int kSecondsPerMinute = 60;
constexpr int kSecondsPerHour = 60 * kSecondsPerMinute;
// Last second of a day (23:59:59); used for midnight wrap checks.
constexpr int kLastSecondOfDay = (24 * kSecondsPerHour) - 1;
constexpr std::size_t kTimeStringLen = 8;

int ParseHmsToSeconds(const std::string& hms) {
  const int hours = std::stoi(hms.substr(0, 2));
  const int minutes = std::stoi(hms.substr(3, 2));
  const int seconds = std::stoi(hms.substr(6, 2));
  return (hours * kSecondsPerHour) + (minutes * kSecondsPerMinute) + seconds;
}

int LocalNowSecondsOfDay() {
  const auto now = std::chrono::system_clock::now();
  const auto local = std::chrono::current_zone()->to_local(now);
  const auto floored = std::chrono::floor<std::chrono::seconds>(local);
  const auto days = std::chrono::floor<std::chrono::days>(floored);
  return static_cast<int>(
      std::chrono::duration_cast<std::chrono::seconds>(floored - days).count());
}

}  // namespace

TEST(GetTimeString, FormatMatchesHHMMSS) {
  const std::string time = df::GetTimeString();
  EXPECT_EQ(time.size(), kTimeStringLen);
  static const std::regex kPattern(R"(^[0-2]\d:[0-5]\d:[0-5]\d$)");
  EXPECT_TRUE(std::regex_match(time, kPattern)) << time;
}

TEST(GetTimeString, NonEmpty) { EXPECT_FALSE(df::GetTimeString().empty()); }

TEST(GetTimeString, StableWithinSameSecond) {
  const std::string first = df::GetTimeString();
  const std::string second = df::GetTimeString();
  const int a = ParseHmsToSeconds(first);
  const int b = ParseHmsToSeconds(second);
  const int delta = std::abs(a - b);
  // Equal, adjacent second, or wrap at midnight (86399 vs 0).
  EXPECT_TRUE(delta <= 1 || delta >= kLastSecondOfDay)
      << first << " vs " << second;
}

TEST(GetTimeString, RoughlyMatchesSystemClock) {
  const std::string time = df::GetTimeString();
  const int got = ParseHmsToSeconds(time);
  const int expected = LocalNowSecondsOfDay();
  const int delta = std::abs(got - expected);
  EXPECT_TRUE(delta <= 1 || delta >= kLastSecondOfDay)
      << time << " vs local " << expected;
}
