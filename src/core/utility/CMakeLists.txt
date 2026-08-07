# Declares an INTERFACE library target named df_utility (no compiled objects).
# INTERFACE = headers/flags only; nothing is built for this target itself.
add_library(df_utility INTERFACE)

# Creates a namespaced alias target df::utility that refers to df_utility.
# Consumers link df::utility; the alias is not a second library.
add_library(df::utility ALIAS df_utility)

# Attaches include directories to df_utility for anyone who links it.
# INTERFACE = these include paths propagate to dependent targets only.
target_include_directories(df_utility INTERFACE
  # BUILD_INTERFACE: path used when building this project (not when installed).
  # Parent of this CMakeLists (src/core) so Google-style includes work:
  #   #include "utility/string.hpp"
  #   #include "utility/time.hpp"
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
)

# Requires C++23 for any target that links df_utility (propagates as INTERFACE).
# cxx_std_23 is a compile feature CMake maps to the right -std=c++23 flag.
target_compile_features(df_utility INTERFACE cxx_std_23)

# Co-located unit tests / microbenchmarks (gated by root options).
df_add_gtest(time_tests
  SOURCES time.test.cpp
  LIBS df::utility
)
df_add_gtest(string_tests
  SOURCES string.test.cpp
  LIBS df::utility
)
df_add_gtest(singleton_tests
  SOURCES singleton.test.cpp
  LIBS df::utility
)
df_add_gtest(clock_tests
  SOURCES clock.test.cpp
  LIBS df::utility
)
df_add_benchmark(smoke_bench
  SOURCES smoke.bench.cpp
  LIBS df::utility
)
