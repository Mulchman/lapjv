include(Format)
include(GoogleTest)

find_package(GTest CONFIG REQUIRED)
find_package(Eigen3 CONFIG REQUIRED)
enable_testing()

add_executable(lapjv_tests
  test_lapjv_upstream_original.cpp
)

target_link_libraries(lapjv_tests
  PRIVATE
    lapjv::lapjv
    lapjv::lapjv_eigen
    Eigen3::Eigen
    GTest::gtest
    GTest::gtest_main
)

if(LAPJV_ENABLE_CLANG_FORMAT)
  Format(lapjv_tests .)
endif()

if(LAPJV_ENABLE_CLANG_TIDY)
  set_target_properties(lapjv_tests PROPERTIES CXX_CLANG_TIDY "clang-tidy")
endif()

gtest_discover_tests(lapjv_tests)
