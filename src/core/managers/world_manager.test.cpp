#include "managers/world_manager.hpp"

#include <gtest/gtest.h>

#include <memory>
#include <ranges>

#include "objects/object.hpp"

namespace {

class WorldManagerTest : public ::testing::Test {
 protected:
  void SetUp() override {
    auto& world = df::WorldManager::GetInstance();
    const auto shut = ShutDown(world);
    ASSERT_TRUE(shut.has_value()) << shut.error();
  }

  void TearDown() override {
    auto& world = df::WorldManager::GetInstance();
    const auto shut = ShutDown(world);
    EXPECT_TRUE(shut.has_value()) << shut.error();
  }
};

}  // namespace

TEST_F(WorldManagerTest, ShutDownClearsObjects) {
  auto& world = df::WorldManager::GetInstance();
  world.InsertObject(std::make_unique<df::GameObject>("test", 1U));
  ASSERT_FALSE(std::ranges::empty(world.GetAllObjects()));

  const auto shut = ShutDown(world);
  ASSERT_TRUE(shut.has_value()) << shut.error();
  EXPECT_TRUE(std::ranges::empty(world.GetAllObjects()));
}

TEST_F(WorldManagerTest, ShutDownClearsObjectsMarkedForDeletion) {
  auto& world = df::WorldManager::GetInstance();
  auto object = std::make_unique<df::GameObject>("doomed", 2U);
  auto& ref = *object;
  world.InsertObject(std::move(object));
  ASSERT_TRUE(world.MarkForDeletion(ref));
  EXPECT_TRUE(std::ranges::empty(world.GetAllObjects()));

  ASSERT_TRUE(ShutDown(world).has_value());
  EXPECT_TRUE(std::ranges::empty(world.GetAllObjects()));
}
