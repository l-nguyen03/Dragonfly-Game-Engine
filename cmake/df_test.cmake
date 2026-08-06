# df_add_gtest(<target>
#   SOURCES <src>...
#   LIBS <lib>...
# )
function(df_add_gtest target_name)
  if(NOT DRAGONFLY_BUILD_TESTS)
    return()
  endif()

  cmake_parse_arguments(DF_GTEST "" "" "SOURCES;LIBS" ${ARGN})
  if(NOT DF_GTEST_SOURCES)
    message(FATAL_ERROR "df_add_gtest(${target_name}): SOURCES is required")
  endif()

  add_executable(${target_name} ${DF_GTEST_SOURCES})
  target_link_libraries(${target_name} PRIVATE GTest::gtest_main ${DF_GTEST_LIBS})

  get_filename_component(_df_module "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
  set_target_properties(${target_name} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/tests/${_df_module}"
  )

  include(GoogleTest)
  gtest_discover_tests(${target_name}
    WORKING_DIRECTORY "${CMAKE_BINARY_DIR}/tests/${_df_module}"
  )
endfunction()

# df_add_benchmark(<target>
#   SOURCES <src>...
#   LIBS <lib>...
# )
function(df_add_benchmark target_name)
  if(NOT DRAGONFLY_BUILD_BENCHMARKS)
    return()
  endif()

  cmake_parse_arguments(DF_BENCH "" "" "SOURCES;LIBS" ${ARGN})
  if(NOT DF_BENCH_SOURCES)
    message(FATAL_ERROR "df_add_benchmark(${target_name}): SOURCES is required")
  endif()

  add_executable(${target_name} ${DF_BENCH_SOURCES})
  target_link_libraries(${target_name} PRIVATE benchmark::benchmark_main ${DF_BENCH_LIBS})

  get_filename_component(_df_module "${CMAKE_CURRENT_SOURCE_DIR}" NAME)
  set_target_properties(${target_name} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/benchmarks/${_df_module}"
  )
endfunction()
