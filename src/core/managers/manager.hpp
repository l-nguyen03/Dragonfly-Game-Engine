#ifndef DRAGONFLY_MANAGER_HPP
#define DRAGONFLY_MANAGER_HPP
#include <expected>
#include <string_view>

namespace df {

class Manager {
 public:
  virtual ~Manager() = 0;
  std::expected<void, std::string_view> StartUp() {
    return StartUpImpl().and_then(
        [&is_started =
             this->is_started_]() -> std::expected<void, std::string_view> {
          is_started = true;
          return {};
        });
  }

  void ShutDown() {
    ShutDownImpl()
        .and_then(
            [&is_started =
                 this->is_started_]() -> std::expected<void, std::string_view> {
              is_started = false;
              return {};
            })
        .value();
  };

  [[nodiscard]] bool IsStarted() const { return is_started_; }

  [[nodiscard]] std::string_view GetType() const { return type_; }

 protected:
  std::string_view type_ = "BaseManager";

  explicit Manager(std::string_view type) : type_(type) {};

 private:
  virtual std::expected<void, std::string_view> StartUpImpl() = 0;
  virtual std::expected<void, std::string_view> ShutDownImpl() = 0;

  bool is_started_{false};
};

inline Manager::~Manager() = default;

}  // namespace df
#endif  // DRAGONFLY_MANAGER_HPP
