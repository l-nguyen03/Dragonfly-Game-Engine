#ifndef DRAGONFLY_GAME_MANAGER_HPP
#define DRAGONFLY_GAME_MANAGER_HPP

#include <atomic>
#include <chrono>
#include <optional>
#include <thread>

#include "managers/log_manager.hpp"
#include "managers/manager.hpp"
#include "utility/clock.hpp"
#include "utility/singleton.hpp"

namespace df {

class GameManager : public Manager, public Singleton<GameManager> {
 public:
  static constexpr std::chrono::milliseconds kDefaultFrameTime{30};

  std::expected<void, std::string_view> Run() {
    std::chrono::milliseconds adjusted_sleep_time{0};
    using namespace std::chrono_literals;
    while (!game_over_.test(std::memory_order_relaxed)) {
      game_clock_.UpdatePreviousTime();
      // Do Stuff
      const auto actual_frame_time = game_clock_.Delta();
      adjusted_sleep_time =
          SleepFor(frame_time_ - actual_frame_time - adjusted_sleep_time)
              .value_or(0ms);
    }
    return {};
  }

  std::optional<std::chrono::milliseconds> SleepFor(
      std::chrono::milliseconds delta) {
    if (delta.count() < 0) {
      return std::nullopt;
    }
    game_clock_.UpdatePreviousTime();
    std::this_thread::sleep_for(delta);
    const auto actual_slept_time = game_clock_.Delta();
    return (actual_slept_time > delta) * (actual_slept_time - delta);
  }

  void SetGameOver() { game_over_.test_and_set(std::memory_order_relaxed); }

 private:
  friend Singleton<GameManager>;
  GameManager() : Manager("GameManager") {};

  std::expected<void, std::string_view> StartUpImpl() override {
    return LogManager::GetInstance()
        .StartUp()
        .and_then([]() {
          return LogManager::GetInstance().WriteLog(LogManager::LogLevel::Info,
                                                    "GameManager started");
        })
        .transform([]([[maybe_unused]] auto byte_written) {});
  };

  std::expected<void, std::string_view> ShutDownImpl() override {
    game_over_.clear(std::memory_order_relaxed);
    return LogManager::GetInstance()
        .ShutDown()
        .and_then([]() {
          return LogManager::GetInstance().WriteLog(LogManager::LogLevel::Info,
                                                    "GameManager shut down");
        })
        .transform([]([[maybe_unused]] auto byte_written) {});
  };

  std::chrono::milliseconds frame_time_{kDefaultFrameTime};
  Clock game_clock_;
  std::atomic_flag game_over_ = ATOMIC_FLAG_INIT;
};

}  // namespace df
#endif  // DRAGONFLY_GAME_MANAGER_HPP
