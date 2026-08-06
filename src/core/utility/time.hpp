#ifndef DRAGONFLY_UTILITY_TIME_HPP
#define DRAGONFLY_UTILITY_TIME_HPP

#include <chrono>
#include <format>

namespace df {

std::string GetTimeString() {
  const auto now = std::chrono::system_clock::now();
  const auto local_time = std::chrono::current_zone()->to_local(now);
  return std::format("{:%H:%M:%S}",
                     std::chrono::floor<std::chrono::seconds>(local_time));
}
}  // namespace df
#endif  // DRAGONFLY_UTILITY_TIME_HPP
