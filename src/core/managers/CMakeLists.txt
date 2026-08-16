# Declares an INTERFACE library target named df_managers (no compiled objects).
# INTERFACE = headers/flags only; nothing is built for this target itself.
add_library(df_managers INTERFACE)

# Creates a namespaced alias target df::managers that refers to df_managers.
# Consumers link df::managers; the alias is not a second library.
add_library(df::managers ALIAS df_managers)

# Attaches include directories to df_managers for anyone who links it.
# INTERFACE = these include paths propagate to dependent targets only.
target_include_directories(df_managers INTERFACE
  # BUILD_INTERFACE: path used when building this project (not when installed).
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
)

# Requires C++23 for any target that links df_managers (propagates as INTERFACE).
# cxx_std_23 is a compile feature CMake maps to the right -std=c++23 flag.
target_compile_features(df_managers INTERFACE cxx_std_23)

# managers depends on utility (include paths and compile features propagate).
target_link_libraries(df_managers INTERFACE df::utility)
target_link_libraries(df_managers INTERFACE df::objects)

# Co-located unit tests (gated by root options).
df_add_gtest(log_manager_tests
  SOURCES log_manager.test.cpp
  LIBS df::managers
)

df_add_gtest(game_manager_tests
  SOURCES game_manager.test.cpp
  LIBS df::managers
)

df_add_gtest(world_manager_tests
  SOURCES world_manager.test.cpp
  LIBS df::managers
)

df_add_gtest(startup_tests
  SOURCES startup.test.cpp
  LIBS df::managers
)

