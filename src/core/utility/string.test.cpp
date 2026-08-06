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

bool HasTimePrefix(const std::string& text) {
  if (text.size() < 8) {
    return false;
  }
  return text[2] == ':' && text[5] == ':' &&
         std::isdigit(static_cast<unsigned char>(text[0])) &&
         std::isdigit(static_cast<unsigned char>(text[1])) &&
         std::isdigit(static_cast<unsigned char>(text[3])) &&
         std::isdigit(static_cast<unsigned char>(text[4])) &&
         std::isdigit(static_cast<unsigned char>(text[6])) &&
         std::isdigit(static_cast<unsigned char>(text[7]));
}

}  // namespace

TEST(WriteMessage, StreamWritesTimeThenFormattedMessage) {
  std::ostringstream stream;
  const std::size_t n = df::WriteMessage(stream, "hello {}", 42);
  const std::string out = stream.str();
  ASSERT_TRUE(HasTimePrefix(out)) << out;
  EXPECT_EQ(out.substr(8), "hello 42");
  EXPECT_EQ(n, out.size());
}

TEST(WriteMessage, StreamReturnValueIsTimePlusMessageBytes) {
  std::ostringstream stream;
  const std::string message = std::format("x{}", 7);
  const std::size_t n = df::WriteMessage(stream, "x{}", 7);
  EXPECT_EQ(n, 8u + message.size());
  EXPECT_EQ(stream.str().size(), n);
}

TEST(WriteMessage, StreamEmptyFormatStillWritesTime) {
  std::ostringstream stream;
  const std::size_t n = df::WriteMessage(stream, "");
  EXPECT_EQ(n, 8u);
  EXPECT_EQ(stream.str().size(), 8u);
  EXPECT_TRUE(HasTimePrefix(stream.str()));
}

TEST(WriteMessage, StreamMultipleArgs) {
  std::ostringstream stream;
  df::WriteMessage(stream, "{}-{}-{}", "a", 1, true);
  const std::string out = stream.str();
  ASSERT_TRUE(HasTimePrefix(out)) << out;
  EXPECT_EQ(out.substr(8), "a-1-true");
}

TEST(WriteMessage, NoStreamWritesToCerr) {
  CerrCapture capture;
  df::WriteMessage("cerr {}", "ok");
  const std::string out = capture.str();
  ASSERT_FALSE(out.empty());
  ASSERT_TRUE(HasTimePrefix(out)) << out;
  EXPECT_EQ(out.substr(8), "cerr ok");
}
