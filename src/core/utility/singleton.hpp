#ifndef DRAGONFLY_SINGLETON_HPP
#define DRAGONFLY_SINGLETON_HPP

namespace df {

template <class T>
class Singleton {
 public:
  Singleton() = default;
  Singleton(const Singleton&) = delete;
  Singleton(Singleton&&) = delete;
  Singleton& operator=(const Singleton&) = delete;
  Singleton& operator=(Singleton&&) = delete;
  ~Singleton() = default;

  static T& GetInstance() {
    static T instance;
    return instance;
  }
};
}  // namespace df
#endif  // DRAGONFLY_UTILITY_UTILITY_HPP
