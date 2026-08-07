#include "utility/string.hpp"

#include <gtest/gtest.h>

#include <cctype>
#include <format>
#include <iostream>
#include <sstream>
#include <string>

namespace {

class CerrCapture {
 public:
  CerrCapture() : previous_(std::cerr.rdbuf(buffer_.rdbuf())) {}
  ~CerrCapture() { std::cerr.rdbuf(previous_); }

  std::string str() const { return buffer_.str(); }

 private:
  std::ostringstream buffer_;
  std::streambuf* previous_;
};

// "HH:MM:SS" prefix written by WriteMessage (8 chars including colons).
constexpr std::size_t kTimePrefixLen = 8;
constexpr std::size_t kHourTens = 0;
constexpr std::size_t kHourOnes = 1;
constexpr std::size_t kFirstColon = 2;
constexpr std::size_t kMinuteTens = 3;
constexpr std::size_t kMinuteOnes = 4;
constexpr std::size_t kSecondColon = 5;
constexpr std::size_t kSecondTens = 6;
constexpr std::size_t kSecondOnes = 7;

bool IsDigit(char c) {
  return std::isdigit(static_cast<unsigned char>(c)) != 0;
}

bool HasTimePrefix(const std::string& text) {
  if (text.size() < kTimePrefixLen) {
    return false;
  }
  return text[kFirstColon] == ':' && text[kSecondColon] == ':' &&
         IsDigit(text[kHourTens]) && IsDigit(text[kHourOnes]) &&
         IsDigit(text[kMinuteTens]) && IsDigit(text[kMinuteOnes]) &&
         IsDigit(text[kSecondTens]) && IsDigit(text[kSecondOnes]);
}

}  // namespace

TEST(WriteMessage, StreamWritesTimeThenFormattedMessage) {
  std::ostringstream stream;
  const std::size_t n = df::WriteMessage(stream, "hello {}", 42);
  const std::string out = stream.str();
  ASSERT_TRUE(HasTimePrefix(out)) << out;
  EXPECT_EQ(out.substr(kTimePrefixLen), "hello 42");
  EXPECT_EQ(n, out.size());
}

TEST(WriteMessage, StreamReturnValueIsTimePlusMessageBytes) {
  std::ostringstream stream;
  const std::string message = std::format("x{}", 7);
  const std::size_t n = df::WriteMessage(stream, "x{}", 7);
  EXPECT_EQ(n, kTimePrefixLen + message.size());
  EXPECT_EQ(stream.str().size(), n);
}

TEST(WriteMessage, StreamEmptyFormatStillWritesTime) {
  std::ostringstream stream;
  const std::size_t n = df::WriteMessage(stream, "");
  EXPECT_EQ(n, kTimePrefixLen);
  EXPECT_EQ(stream.str().size(), kTimePrefixLen);
  EXPECT_TRUE(HasTimePrefix(stream.str()));
}

TEST(WriteMessage, StreamMultipleArgs) {
  std::ostringstream stream;
  df::WriteMessage(stream, "{}-{}-{}", "a", 1, true);
  const std::string out = stream.str();
  ASSERT_TRUE(HasTimePrefix(out)) << out;
  EXPECT_EQ(out.substr(kTimePrefixLen), "a-1-true");
}

TEST(WriteMessage, NoStreamWritesToCerr) {
  CerrCapture capture;
  df::WriteMessage("cerr {}", "ok");
  const std::string out = capture.str();
  ASSERT_FALSE(out.empty());
  ASSERT_TRUE(HasTimePrefix(out)) << out;
  EXPECT_EQ(out.substr(kTimePrefixLen), "cerr ok");
}
