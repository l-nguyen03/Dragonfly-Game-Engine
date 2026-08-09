#ifndef DRAGONFLY_GAME_OBJECT_HPP
#define DRAGONFLY_GAME_OBJECT_HPP

#include <optional>
#include <string_view>

#include "objects/vector.hpp"

namespace df {
class GameObject {
 public:
  GameObject(std::string_view type, unsigned int id) : type_(type), id_(id) {};

  ~GameObject() = default;
  GameObject(const GameObject&) = delete;
  GameObject(GameObject&&) = default;
  GameObject& operator=(const GameObject&) = delete;
  GameObject& operator=(GameObject&&) = delete;

  [[nodiscard]] Vector GetPosition() const noexcept { return position_; }

  void MoveTo(Vector desired) noexcept { position_ = desired; }

 private:
  Vector position_;
  std::optional<unsigned int> id_;
  const std::string_view type_;
};
}  // namespace df
#endif  // DRAGONFLY_OBJECT_HPP
