#include "utility/singleton.hpp"

#include <gtest/gtest.h>

#include <type_traits>

namespace {

struct Dummy {
  int value = 0;
};

}  // namespace

TEST(Singleton, GetInstanceSameAddress) {
  Dummy& a = df::Singleton<Dummy>::GetInstance();
  Dummy& b = df::Singleton<Dummy>::GetInstance();
  EXPECT_EQ(&a, &b);
}

TEST(Singleton, GetInstanceIsUsable) {
  Dummy& first = df::Singleton<Dummy>::GetInstance();
  first.value = 99;
  EXPECT_EQ(df::Singleton<Dummy>::GetInstance().value, 99);
}

TEST(Singleton, NotCopyableNotMovable) {
  static_assert(!std::is_copy_constructible_v<df::Singleton<Dummy>>);
  static_assert(!std::is_copy_assignable_v<df::Singleton<Dummy>>);
  static_assert(!std::is_move_constructible_v<df::Singleton<Dummy>>);
  static_assert(!std::is_move_assignable_v<df::Singleton<Dummy>>);
  SUCCEED();
}
