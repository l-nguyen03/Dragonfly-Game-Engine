#ifndef DRAGONFLY_STARTUP_HPP
#define DRAGONFLY_STARTUP_HPP

#include <array>
#include <cstdint>
#include <expected>
#include <string_view>
#include <utility>

#include "managers/game_manager.hpp"
#include "managers/log_manager.hpp"
#include "managers/world_manager.hpp"

namespace df {

enum class ManagerKind : std::uint8_t { Log, World, Game };

constexpr std::array kStartupOrder{ManagerKind::Log, ManagerKind::World,
                                   ManagerKind::Game};

constexpr std::array kShutdownOrder{ManagerKind::Game, ManagerKind::World,
                                    ManagerKind::Log};

inline std::expected<void, std::string_view> StartUp(ManagerKind kind) {
  switch (kind) {
    case ManagerKind::Log:
      return StartUp(LogManager::GetInstance());
    case ManagerKind::World:
      return StartUp(WorldManager::GetInstance());
    case ManagerKind::Game:
      return StartUp(GameManager::GetInstance());
  }
  std::unreachable();
}

inline std::expected<void, std::string_view> ShutDown(ManagerKind kind) {
  switch (kind) {
    case ManagerKind::Log:
      return ShutDown(LogManager::GetInstance());
    case ManagerKind::World:
      return ShutDown(WorldManager::GetInstance());
    case ManagerKind::Game:
      return ShutDown(GameManager::GetInstance());
  }
  std::unreachable();
}

namespace startup_detail {
inline bool managers_started = false;
}

inline std::expected<void, std::string_view> StartManagers() {
  if (startup_detail::managers_started) {
    return std::unexpected("All Managers are already started");
  }

  for (const auto kind : kStartupOrder) {
    if (auto r = StartUp(kind); !r) {
      return r;
    }
  }
  startup_detail::managers_started = true;
  return {};
}

inline std::expected<void, std::string_view> StopManagers() {
  if (!startup_detail::managers_started) {
    return std::unexpected("All Managers are already shutdown");
  }
  for (const auto kind : kShutdownOrder) {
    if (auto r = ShutDown(kind); !r) {
      return r;
    }
  }
  startup_detail::managers_started = false;
  return {};
}

}  // namespace df
#endif  // DRAGONFLY_STARTUP_HPP
