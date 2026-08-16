#ifndef DRAGONFLY_WORLD_MANAGER_HPP
#define DRAGONFLY_WORLD_MANAGER_HPP

#include <algorithm>
#include <expected>
#include <memory>
#include <ranges>
#include <string_view>
#include <utility>
#include <vector>

#include "objects/object.hpp"
#include "utility/singleton.hpp"

namespace df {

class WorldManager : public Singleton<WorldManager> {
 public:
  static constexpr std::string_view kName = "WorldManager";

  void InsertObject(std::unique_ptr<GameObject> object) {
    active_objects_.emplace_back(std::move(object));
  }

  bool RemoveObject(GameObject& object) {
    return static_cast<bool>(ExtractActive(object));
  }

  bool MarkForDeletion(GameObject& object) {
    auto extracted = ExtractActive(object);
    if (!extracted) {
      return false;
    }
    to_be_deleted_objects_.push_back(std::move(extracted));
    return true;
  }

  [[nodiscard]] decltype(auto) GetAllObjects() const {
    return active_objects_ |
           std::views::transform([](const std::unique_ptr<GameObject>& object)
                                     -> const GameObject& { return *object; });
  }

  [[nodiscard]] decltype(auto) GetAllObjects() {
    return active_objects_ |
           std::views::transform(
               [](const std::unique_ptr<GameObject>& object) -> GameObject& {
                 return *object;
               });
  }

  [[nodiscard]] std::vector<std::string_view> GetObjectTypes() const {
    return active_objects_ | std::views::transform([](const auto& object) {
             return object->type;
           }) |
           std::ranges::to<std::vector<std::string_view>>();
  }

  void Update() { to_be_deleted_objects_.clear(); }

 private:
  friend Singleton<WorldManager>;
  WorldManager() = default;

  friend std::expected<void, std::string_view> StartUp(WorldManager& manager) {
    return {};
  }

  friend std::expected<void, std::string_view> ShutDown(WorldManager& manager) {
    manager.active_objects_.clear();
    manager.to_be_deleted_objects_.clear();
    return {};
  }

  std::unique_ptr<GameObject> ExtractActive(GameObject& object) {
    const auto it = std::ranges::find_if(
        active_objects_,
        [&object](const auto& active) { return active.get() == &object; });
    if (it == active_objects_.end()) {
      return nullptr;
    }
    std::swap(*it, active_objects_.back());
    auto extracted = std::move(active_objects_.back());
    active_objects_.pop_back();
    return extracted;
  }

  std::vector<std::unique_ptr<GameObject>> active_objects_;
  std::vector<std::unique_ptr<GameObject>> to_be_deleted_objects_;
};

}  // namespace df
#endif  // DRAGONFLY_WORLD_MANAGER_HPP
