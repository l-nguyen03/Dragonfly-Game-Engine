cmake_minimum_required(VERSION 3.20)
project(dragonfly LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(DRAGONFLY_BUILD_TESTS "Build Google Test targets" ON)
option(DRAGONFLY_BUILD_BENCHMARKS "Build Google Benchmark targets" ON)

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/df_test.cmake")

if(DRAGONFLY_BUILD_TESTS)
  enable_testing()
  find_package(GTest REQUIRED)
endif()

if(DRAGONFLY_BUILD_BENCHMARKS)
  find_package(benchmark REQUIRED)
endif()

add_subdirectory(src/core/utility)
add_subdirectory(src/core/managers)
add_subdirectory(src/core/objects)

add_executable(dragonfly src/main.cpp)
target_link_libraries(dragonfly PRIVATE df::managers df::objects)

install(TARGETS dragonfly RUNTIME DESTINATION bin)
