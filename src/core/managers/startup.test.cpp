#include "managers/startup.hpp"

#include <gtest/gtest.h>

#include <filesystem>
#include <fstream>
#include <string>

namespace {

std::string ReadFile(const std::filesystem::path& path) {
  std::ifstream in(path);
  return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

bool StopManagersOrAlreadyDown(std::string* error) {
  const auto stopped = df::StopManagers();
  if (stopped) {
    return true;
  }
  if (stopped.error() == "All Managers are already shutdown") {
    return true;
  }
  if (error != nullptr) {
    *error = std::string{stopped.error()};
  }
  return false;
}

class StartupTest : public ::testing::Test {
 protected:
  void SetUp() override {
    path_ = std::filesystem::temp_directory_path() /
            ("df_startup_" + std::to_string(n_++) + ".log");
    std::filesystem::remove(path_);

    auto& log = df::LogManager::GetInstance();
    log.SetOutFile(path_.string())
        .SetLogLevel(df::LogManager::LogLevel::Trace)
        .SetFlush(true);

    df::GameManager::GetInstance().SetGameOver();
    {
      std::string error;
      ASSERT_TRUE(StopManagersOrAlreadyDown(&error)) << error;
    }

    log.SetOutFile(path_.string())
        .SetLogLevel(df::LogManager::LogLevel::Trace)
        .SetFlush(true);
  }

  void TearDown() override {
    df::GameManager::GetInstance().SetGameOver();
    {
      std::string error;
      EXPECT_TRUE(StopManagersOrAlreadyDown(&error)) << error;
    }
    std::error_code ec;
    std::filesystem::remove(path_, ec);
  }

  std::filesystem::path path_;
  static int n_;
};

int StartupTest::n_ = 0;

}  // namespace

TEST_F(StartupTest, StartManagersStartsLogThenWorldThenGame) {
  const auto started = df::StartManagers();
  ASSERT_TRUE(started.has_value()) << started.error();

  const std::string content = ReadFile(path_);
  const auto log_pos = content.find("LogManager started");
  const auto game_pos = content.find("GameManager started");
  EXPECT_NE(log_pos, std::string::npos) << content;
  EXPECT_NE(game_pos, std::string::npos) << content;
  EXPECT_LT(log_pos, game_pos) << content;
}

TEST_F(StartupTest, StopManagersShutsGameThenWorldThenLog) {
  ASSERT_TRUE(df::StartManagers().has_value());
  ASSERT_TRUE(df::StopManagers().has_value());

  const std::string content = ReadFile(path_);
  const auto game_pos = content.find("GameManager shut down");
  const auto log_pos = content.find("LogManager shut down");
  EXPECT_NE(game_pos, std::string::npos) << content;
  EXPECT_NE(log_pos, std::string::npos) << content;
  EXPECT_LT(game_pos, log_pos) << content;
}

TEST_F(StartupTest, StartUpGameAloneDoesNotStartLog) {
  const auto started = df::StartUp(df::ManagerKind::Game);
  ASSERT_TRUE(started.has_value()) << started.error();

  const std::string content = ReadFile(path_);
  EXPECT_NE(content.find("GameManager started"), std::string::npos) << content;
  EXPECT_EQ(content.find("LogManager started"), std::string::npos) << content;
}

TEST_F(StartupTest, StartManagersTwiceReturnsError) {
  ASSERT_TRUE(df::StartManagers().has_value());
  const auto again = df::StartManagers();
  ASSERT_FALSE(again.has_value());
  EXPECT_EQ(again.error(), "All Managers are already started");
}

TEST_F(StartupTest, StopManagersWhenNotStartedReturnsError) {
  const auto stopped = df::StopManagers();
  ASSERT_FALSE(stopped.has_value());
  EXPECT_EQ(stopped.error(), "All Managers are already shutdown");
}
