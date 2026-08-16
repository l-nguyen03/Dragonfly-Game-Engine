#ifndef DRAGONFLY_EVENT_HPP
#define DRAGONFLY_EVENT_HPP

#include <string_view>

namespace df {
class Event {
 public:
  const std::string_view type = "df::undefined";
  virtual ~Event() = default;

 protected:
  explicit Event(std::string_view type) : type(type) {};
};

class StepEvent : public Event {
 public:
  ~StepEvent() override = default;

  explicit StepEvent(std::size_t init_step_count)
      : Event("df::step"), step_count_(init_step_count) {};

  void AdvanceStep() { step_count_++; }

 private:
  std::size_t step_count_;
};
}  // namespace df
#endif  // DRAGONFLY_EVENT_HPP
