#ifndef DRAGONFLY_SINGLETON_HPP
#define DRAGONFLY_SINGLETON_HPP

namespace df {
template <class T>
class Singleton {
 public:
  Singleton(const Singleton&) = delete;
  Singleton(Singleton&&) = delete;
  Singleton& operator=(const Singleton&) = delete;
  Singleton& operator=(Singleton&&) = delete;

  static T& GetInstance() {
    static T instance;
    return instance;
  }

 protected:
  ~Singleton() = default;

 private:
  friend T;
  Singleton() = default;
};
}  // namespace df
#endif  // DRAGONFLY_SINGLETON_HPP
