# Declares an INTERFACE library target named df_objects (no compiled objects).
# INTERFACE = headers/flags only; nothing is built for this target itself.
add_library(df_objects INTERFACE)

# Creates a namespaced alias target df::objects that refers to df_objects.
# Consumers link df::objects; the alias is not a second library.
add_library(df::objects ALIAS df_objects)

# Attaches include directories to df_objects for anyone who links it.
# INTERFACE = these include paths propagate to dependent targets only.
target_include_directories(df_objects INTERFACE
  # BUILD_INTERFACE: path used when building this project (not when installed).
  # Parent of this CMakeLists (src/core) so Google-style includes work:
  #   #include "objects/vector.hpp"
  #   #include "objects/object.hpp"
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/..>
)

# Requires C++23 for any target that links df_objects (propagates as INTERFACE).
# cxx_std_23 is a compile feature CMake maps to the right -std=c++23 flag.
target_compile_features(df_objects INTERFACE cxx_std_23)

# Co-located unit tests (gated by root options).
df_add_gtest(vector_tests
  SOURCES vector.test.cpp
  LIBS df::objects
)
