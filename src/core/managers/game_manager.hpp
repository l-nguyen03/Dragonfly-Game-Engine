#ifndef DRAGONFLY_GAME_MANAGER_HPP
#define DRAGONFLY_GAME_MANAGER_HPP

#include <atomic>
#include <chrono>
#include <expected>
#include <optional>
#include <string_view>
#include <thread>

#include "managers/log_manager.hpp"
#include "managers/world_manager.hpp"
#include "objects/event.hpp"
#include "utility/clock.hpp"
#include "utility/singleton.hpp"

namespace df {

class GameManager : public Singleton<GameManager> {
 public:
  static constexpr std::string_view kName = "GameManager";
  static constexpr std::chrono::milliseconds kDefaultFrameTime{30};

  std::expected<void, std::string_view> Run() {
    std::size_t step{0};
    std::chrono::milliseconds adjusted_sleep_time{0};
    StepEvent event{step};
    using namespace std::chrono_literals;
    while (!game_over_.test(std::memory_order_relaxed)) {
      game_clock_.UpdatePreviousTime();
      // Do Stuff
      for (auto& object : WorldManager::GetInstance().GetAllObjects()) {
        object.HandleEvent(event);
      };
      const auto actual_frame_time = game_clock_.Delta();
      adjusted_sleep_time =
          SleepFor(frame_time_ - actual_frame_time - adjusted_sleep_time)
              .value_or(0ms);
      event.AdvanceStep();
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
  GameManager() = default;

  friend std::expected<void, std::string_view> StartUp(GameManager& manager) {
    manager.game_over_.clear(std::memory_order_relaxed);
    if (const auto r = LogManager::GetInstance().WriteLog(
            LogManager::LogLevel::Info, "{} started", kName);
        !r) {
      return std::unexpected(r.error());
    }
    return {};
  }

  friend std::expected<void, std::string_view> ShutDown(GameManager& manager) {
    manager.game_over_.clear(std::memory_order_relaxed);
    if (const auto r = LogManager::GetInstance().WriteLog(
            LogManager::LogLevel::Info, "{} shut down", kName);
        !r) {
      return std::unexpected(r.error());
    }
    return {};
  }

  std::chrono::milliseconds frame_time_{kDefaultFrameTime};
  Clock game_clock_;
  std::atomic_flag game_over_ = ATOMIC_FLAG_INIT;
};

}  // namespace df
#endif  // DRAGONFLY_GAME_MANAGER_HPP
