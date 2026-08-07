#ifndef DRAGONFLY_UTILITY_CLOCK_HPP
#define DRAGONFLY_UTILITY_CLOCK_HPP

#include <chrono>
namespace df {
class Clock {
 public:
  Clock() : previous_time_(Now()) {};

  [[nodiscard]] std::chrono::milliseconds Delta() const {
    return Now() - previous_time_;
  }

  std::chrono::milliseconds UpdatePreviousTime() {
    auto now = Now();
    auto elapsed_time = now - previous_time_;
    previous_time_ = now;
    return elapsed_time;
  }

  static std::chrono::milliseconds Now() noexcept {
    return std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now().time_since_epoch());
  }

 private:
  std::chrono::milliseconds previous_time_;
};
}  // namespace df
#endif  // DRAGONFLY_UTILITY_CLOCK_HPP
