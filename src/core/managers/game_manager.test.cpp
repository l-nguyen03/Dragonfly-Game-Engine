#include "managers/game_manager.hpp"

#include <gtest/gtest.h>

#include <chrono>
#include <filesystem>
#include <fstream>
#include <latch>
#include <string>
#include <thread>

namespace {

using namespace std::chrono_literals;

constexpr auto kLatchTimeout = 2s;
constexpr auto kTimingSlack = 150ms;
constexpr auto kSleepRequest = 20ms;

std::string ReadFile(const std::filesystem::path& path) {
  std::ifstream in(path);
  return {std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>()};
}

// Poll latch.try_wait until timeout so a stuck Run fails the test instead of
// hanging CI.
bool WaitForLatch(std::latch& done, std::chrono::milliseconds timeout) {
  const auto deadline = std::chrono::steady_clock::now() + timeout;
  while (!done.try_wait()) {
    if (std::chrono::steady_clock::now() >= deadline) {
      return false;
    }
    std::this_thread::sleep_for(1ms);
  }
  return true;
}

// Runs GameManager::Run on a jthread; signals a latch on exit. Destructor
// always SetGameOver so teardown cannot deadlock on a still-running loop.
class RunOnThread {
 public:
  RunOnThread()
      : worker_([this] {
          // Latch publish after write: readers after WaitDone/IsDone see
          // run_ok_.
          run_ok_ = df::GameManager::GetInstance().Run().has_value();
          done_.count_down();
        }) {}

  ~RunOnThread() {
    df::GameManager::GetInstance().SetGameOver();
    // jthread joins on destruction after SetGameOver.
  }

  RunOnThread(const RunOnThread&) = delete;
  RunOnThread(RunOnThread&&) = delete;
  RunOnThread& operator=(const RunOnThread&) = delete;
  RunOnThread& operator=(RunOnThread&&) = delete;

  [[nodiscard]] bool WaitDone(
      std::chrono::milliseconds timeout = kLatchTimeout) {
    return WaitForLatch(done_, timeout);
  }

  // Non-blocking: true once Run has returned and count_down ran.
  [[nodiscard]] bool IsDone() const { return done_.try_wait(); }

  // Valid only after WaitDone() / IsDone().
  [[nodiscard]] bool RunOk() const { return run_ok_; }

 private:
  std::latch done_{1};
  bool run_ok_{false};
  std::jthread worker_;
};

class GameManagerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    path_ = std::filesystem::temp_directory_path() /
            ("df_game_" + std::to_string(n_++) + ".log");
    std::filesystem::remove(path_);

    auto& log = df::LogManager::GetInstance();
    if (log.IsStarted()) {
      const auto shut = log.ShutDown();
      ASSERT_TRUE(shut.has_value()) << shut.error();
    }
    log.SetOutFile(path_.string())
        .SetLogLevel(df::LogManager::LogLevel::Trace)
        .SetFlush(true);

    auto& game = df::GameManager::GetInstance();
    // Stop a leaked Run and clear sticky game_over_ via ShutDownImpl.
    game.SetGameOver();
    {
      const auto shut = game.ShutDown();
      ASSERT_TRUE(shut.has_value()) << shut.error();
    }

    // GameManager::ShutDown shuts LogManager; re-point log for this test.
    if (log.IsStarted()) {
      const auto shut = log.ShutDown();
      ASSERT_TRUE(shut.has_value()) << shut.error();
    }
    log.SetOutFile(path_.string())
        .SetLogLevel(df::LogManager::LogLevel::Trace)
        .SetFlush(true);
  }

  void TearDown() override {
    auto& game = df::GameManager::GetInstance();
    game.SetGameOver();
    // Always ShutDown so game_over_ is cleared even when IsStarted is false.
    {
      const auto shut = game.ShutDown();
      EXPECT_TRUE(shut.has_value()) << shut.error();
    }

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

int GameManagerTest::n_ = 0;

}  // namespace

TEST_F(GameManagerTest, GetTypeIsGameManager) {
  EXPECT_EQ(df::GameManager::GetInstance().GetType(), "GameManager");
}

TEST_F(GameManagerTest, IsStartedFalseByDefault) {
  EXPECT_FALSE(df::GameManager::GetInstance().IsStarted());
}

TEST_F(GameManagerTest, SleepForNegativeReturnsNullopt) {
  const auto result = df::GameManager::GetInstance().SleepFor(-1ms);
  EXPECT_FALSE(result.has_value());
}

TEST_F(GameManagerTest, SleepForZeroReturnsValue) {
  const auto before = df::Clock::Now();
  const auto result = df::GameManager::GetInstance().SleepFor(0ms);
  const auto elapsed = df::Clock::Now() - before;

  // value_or avoids bugprone-unchecked-optional-access (gtest ASSERT is
  // opaque).
  const auto overshoot = result.value_or(-1ms);
  EXPECT_GE(overshoot.count(), 0);
  EXPECT_LE(elapsed, kTimingSlack);
}

TEST_F(GameManagerTest, SleepForPositiveSleepsAtLeastRequested) {
  const auto before = df::Clock::Now();
  const auto result = df::GameManager::GetInstance().SleepFor(kSleepRequest);
  const auto elapsed = df::Clock::Now() - before;

  const auto overshoot = result.value_or(-1ms);
  EXPECT_GE(overshoot.count(), 0);
  EXPECT_GE(elapsed, kSleepRequest);
  EXPECT_LE(elapsed, kSleepRequest + kTimingSlack);
}

TEST_F(GameManagerTest, RunExitsImmediatelyWhenAlreadyGameOver) {
  auto& game = df::GameManager::GetInstance();
  game.SetGameOver();

  const auto before = df::Clock::Now();
  const auto result = game.Run();
  const auto elapsed = df::Clock::Now() - before;

  ASSERT_TRUE(result.has_value()) << result.error();
  EXPECT_LT(elapsed, df::GameManager::kDefaultFrameTime + kTimingSlack);
}

TEST_F(GameManagerTest, RunBlocksUntilSetGameOver) {
  RunOnThread run;
  std::this_thread::sleep_for(df::GameManager::kDefaultFrameTime / 2);
  // Run() always returns success when it exits; the discriminating check is
  // that it is still blocking mid-window (loop entered, flag not already set).
  EXPECT_FALSE(run.IsDone()) << "Run exited before SetGameOver";
  df::GameManager::GetInstance().SetGameOver();

  ASSERT_TRUE(run.WaitDone()) << "Run did not exit within latch timeout";
  EXPECT_TRUE(run.RunOk());
}

TEST_F(GameManagerTest, RunApproximatesFramePacingForMultipleFrames) {
  constexpr int kFrames = 2;
  const auto budget = kFrames * df::GameManager::kDefaultFrameTime;

  const auto wall_start = df::Clock::Now();
  RunOnThread run;
  std::this_thread::sleep_for(budget);
  df::GameManager::GetInstance().SetGameOver();

  ASSERT_TRUE(run.WaitDone()) << "Run did not exit within latch timeout";
  EXPECT_TRUE(run.RunOk());
  const auto wall = df::Clock::Now() - wall_start;

  // Lower bound: roughly at least one full frame of paced sleep while running.
  // (Run always returns {}; wall time is the discriminating check.)
  EXPECT_GE(wall, df::GameManager::kDefaultFrameTime);
  EXPECT_LE(wall, budget + kTimingSlack);
}

TEST_F(GameManagerTest, StartUpStartsLogManagerAndWritesLine) {
  auto& game = df::GameManager::GetInstance();
  const auto started = game.StartUp();
  ASSERT_TRUE(started.has_value()) << started.error();

  EXPECT_TRUE(game.IsStarted());
  EXPECT_TRUE(df::LogManager::GetInstance().IsStarted());

  const std::string content = ReadFile(path_);
  EXPECT_NE(content.find("GameManager started"), std::string::npos) << content;
  EXPECT_NE(content.find("LogManager started"), std::string::npos) << content;
}

TEST_F(GameManagerTest, ShutDownWritesLineAndClearsStarted) {
  auto& game = df::GameManager::GetInstance();
  ASSERT_TRUE(game.StartUp().has_value());
  ASSERT_TRUE(game.ShutDown().has_value());
  EXPECT_FALSE(game.IsStarted());

  const std::string content = ReadFile(path_);
  EXPECT_NE(content.find("GameManager shut down"), std::string::npos)
      << content;
  EXPECT_NE(content.find("LogManager shut down"), std::string::npos) << content;
}

TEST_F(GameManagerTest, ShutDownClearsGameOverSoRunCanLoopAgain) {
  auto& game = df::GameManager::GetInstance();
  game.SetGameOver();
  // Clears game_over_ via ShutDownImpl.
  ASSERT_TRUE(game.ShutDown().has_value());

  // Re-arm log after ShutDown (LogManager was shut down by GameManager).
  auto& log = df::LogManager::GetInstance();
  log.SetOutFile(path_.string())
      .SetLogLevel(df::LogManager::LogLevel::Trace)
      .SetFlush(true);

  RunOnThread run;
  std::this_thread::sleep_for(df::GameManager::kDefaultFrameTime / 2);
  // Run always returns {} on exit, so success is not discriminating. If
  // ShutDown left game_over_ set, Run would already be done here.
  EXPECT_FALSE(run.IsDone())
      << "Run finished early; ShutDown likely did not clear game_over_";
  game.SetGameOver();

  ASSERT_TRUE(run.WaitDone()) << "Run did not exit within latch timeout";
  EXPECT_TRUE(run.RunOk());
}
