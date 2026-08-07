#include "managers/log_manager.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>

namespace {

std::string ReadFile(const std::filesystem::path& path) {
  std::ifstream in(path);
  return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

class LogManagerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    path_ = std::filesystem::temp_directory_path() /
            ("df_log_" + std::to_string(n_++) + ".log");
    std::filesystem::remove(path_);
    auto& log = df::LogManager::GetInstance();
    if (log.IsStarted()) {
      const auto shut = log.ShutDown();
      ASSERT_TRUE(shut.has_value()) << shut.error();
    }
    log.SetOutFile(path_.string())
        .SetLogLevel(df::LogManager::LogLevel::Trace)
        .SetFlush(true);
  }

  void TearDown() override {
    auto& log = df::LogManager::GetInstance();
    if (log.IsStarted()) {
      const auto shut = log.ShutDown();
      EXPECT_TRUE(shut.has_value()) << shut.error();
    }
    std::error_code ec;
    std::filesystem::remove(path_, ec);
  }

  std::filesystem::path path_;
  static int n_;
};

int LogManagerTest::n_ = 0;

}  // namespace

TEST_F(LogManagerTest, GetInstanceSameInstance) {
  EXPECT_EQ(&df::LogManager::GetInstance(), &df::LogManager::GetInstance());
}

TEST_F(LogManagerTest, SetOutFileThenWriteLogSuccess) {
  auto& log = df::LogManager::GetInstance();
  const auto result =
      log.WriteLog(df::LogManager::LogLevel::Info, "hello {}", 1);
  ASSERT_TRUE(result.has_value());
  EXPECT_GT(*result, 0U);
  const std::string content = ReadFile(path_);
  ASSERT_GE(content.size(), 8U) << content;
  EXPECT_EQ(content.substr(8), "hello 1") << content;
}

TEST_F(LogManagerTest, WriteLogFileClosedReturnsError) {
  // Re-open with an empty/unusable path so the stream is not open.
  auto& log = df::LogManager::GetInstance();
  log.SetOutFile("");
  const auto result =
      log.WriteLog(df::LogManager::LogLevel::Info, "should fail");
  ASSERT_FALSE(result.has_value());
  EXPECT_EQ(result.error(), "File is closed");
}

TEST_F(LogManagerTest, WriteLogBelowThresholdReturnsZero) {
  auto& log = df::LogManager::GetInstance();
  log.SetLogLevel(df::LogManager::LogLevel::Warn);
  const auto result =
      log.WriteLog(df::LogManager::LogLevel::Info, "filtered {}", 1);
  ASSERT_TRUE(result.has_value());
  EXPECT_EQ(*result, 0U);
  EXPECT_TRUE(ReadFile(path_).empty());
}

TEST_F(LogManagerTest, SetLogLevelFiltersWrites) {
  auto& log = df::LogManager::GetInstance();
  log.SetLogLevel(df::LogManager::LogLevel::Warn);

  EXPECT_EQ(log.WriteLog(df::LogManager::LogLevel::Trace, "t").value_or(999),
            0U);
  EXPECT_EQ(log.WriteLog(df::LogManager::LogLevel::Debug, "d").value_or(999),
            0U);
  EXPECT_EQ(log.WriteLog(df::LogManager::LogLevel::Info, "i").value_or(999),
            0U);

  const auto warn = log.WriteLog(df::LogManager::LogLevel::Warn, "warn-msg");
  const auto err = log.WriteLog(df::LogManager::LogLevel::Error, "err-msg");
  ASSERT_TRUE(warn.has_value());
  ASSERT_TRUE(err.has_value());
  EXPECT_GT(*warn, 0U);
  EXPECT_GT(*err, 0U);

  const std::string content = ReadFile(path_);
  EXPECT_EQ(content.find('t'), std::string::npos);
  EXPECT_EQ(content.find('d'), std::string::npos);
  EXPECT_EQ(content.find('i'), std::string::npos);
  EXPECT_NE(content.find("warn-msg"), std::string::npos) << content;
  EXPECT_NE(content.find("err-msg"), std::string::npos) << content;
}

TEST_F(LogManagerTest, SetFlushTrueStillSucceeds) {
  auto& log = df::LogManager::GetInstance();
  log.SetFlush(true);
  const auto result = log.WriteLog(df::LogManager::LogLevel::Info, "flushed");
  ASSERT_TRUE(result.has_value());
  EXPECT_NE(ReadFile(path_).find("flushed"), std::string::npos);
}

TEST_F(LogManagerTest, StartUpWritesStartedLine) {
  auto& log = df::LogManager::GetInstance();
  const auto started = log.StartUp();
  ASSERT_TRUE(started.has_value()) << started.error();
  EXPECT_TRUE(log.IsStarted());
  const std::string content = ReadFile(path_);
  EXPECT_NE(content.find("LogManager started"), std::string::npos) << content;
}

TEST_F(LogManagerTest, ShutDownWritesShutdownLine) {
  auto& log = df::LogManager::GetInstance();
  ASSERT_TRUE(log.StartUp().has_value());
  ASSERT_TRUE(log.ShutDown().has_value());
  EXPECT_FALSE(log.IsStarted());
  const std::string content = ReadFile(path_);
  EXPECT_NE(content.find("LogManager shut down"), std::string::npos) << content;
}

TEST_F(LogManagerTest, FluentSettersReturnSameInstance) {
  auto& log = df::LogManager::GetInstance();
  EXPECT_EQ(&log.SetFlush(true), &log);
  EXPECT_EQ(&log.SetLogLevel(df::LogManager::LogLevel::Debug), &log);
  EXPECT_EQ(&log.SetOutFile(path_.string()), &log);
}
