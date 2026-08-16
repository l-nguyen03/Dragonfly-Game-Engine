#ifndef DRAGONFLY_GAME_OBJECT_HPP
#define DRAGONFLY_GAME_OBJECT_HPP

#include <optional>
#include <string_view>

#include "objects/event.hpp"
#include "objects/vector.hpp"

namespace df {
class GameObject {
 public:
  GameObject(std::string_view type, unsigned int id) : type(type), id_(id) {};

  ~GameObject() = default;
  GameObject(const GameObject&) = delete;
  GameObject(GameObject&&) = default;
  GameObject& operator=(const GameObject&) = delete;
  GameObject& operator=(GameObject&&) = delete;

  [[nodiscard]] Vector GetPosition() const noexcept { return position_; }

  void MoveTo(Vector desired) noexcept { position_ = desired; }

  virtual bool HandleEvent(const Event& event) { return true; };

  const std::string_view type;

 private:
  Vector position_;
  std::optional<unsigned int> id_;
};
}  // namespace df
#endif  // DRAGONFLY_OBJECT_HPP
