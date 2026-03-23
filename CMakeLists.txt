cmake_minimum_required(VERSION 3.28)

if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR AND NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")
endif()

project(lapjv
  VERSION 1.0.0
  DESCRIPTION "Modernized C++ Jonker-Volgenant LAP solver"
  HOMEPAGE_URL "https://github.com/src-d/lapjv"
  LANGUAGES CXX
)

include(CheckCXXCompilerFlag)
include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(CTest)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")
set(CMAKE_CXX_FLAGS_DEBUG "${CMAKE_CXX_FLAGS_DEBUG} -g")

option(LAPJV_BUILD_TESTS "Build unit tests" ${PROJECT_IS_TOP_LEVEL})
option(LAPJV_BUILD_BENCHMARKS "Build benchmarks" ${PROJECT_IS_TOP_LEVEL})
option(LAPJV_ENABLE_CLANG_FORMAT "Run clang-format as part of target builds" OFF)
option(LAPJV_ENABLE_CLANG_TIDY "Run clang-tidy during compilation" OFF)
option(LAPJV_ENABLE_OPENMP_SIMD "Enable OpenMP SIMD compile flags when supported" ON)
option(LAPJV_ENABLE_AVX2 "Enable AVX2 compile flags on x86 when supported" ON)
option(LAPJV_ENABLE_EIGEN_ADAPTER "Enable optional Eigen adapter target" ON)
option(LAPJV_USE_CXX20 "Fallback project language level to C++20" OFF)

if(LAPJV_USE_CXX20)
  set(CMAKE_CXX_STANDARD 20)
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}/cmake")

if(NOT LAPJV_BUILD_TESTS)
  set(BUILD_TESTING OFF CACHE BOOL "Enable testing" FORCE)
endif()

if(MSVC)
  set(LAPJV_WARNING_FLAGS /W4 /WX)
else()
  set(LAPJV_WARNING_FLAGS
    -Wall
    -Werror
    -Wextra
    -Wpedantic
    -Wpessimizing-move
    -fPIC
  )
endif()

set(LAPJV_X86 FALSE)
if(CMAKE_SYSTEM_PROCESSOR MATCHES "^(x86_64|amd64|AMD64|i[3-6]86)$")
  set(LAPJV_X86 TRUE)
endif()

set(LAPJV_OPENMP_SIMD_FLAG "")
if(LAPJV_ENABLE_OPENMP_SIMD)
  check_cxx_compiler_flag("-fopenmp-simd" LAPJV_HAS_OPENMP_SIMD_FLAG)
  if(LAPJV_HAS_OPENMP_SIMD_FLAG AND NOT MSVC)
    set(LAPJV_OPENMP_SIMD_FLAG "-fopenmp-simd")
  endif()
endif()

set(LAPJV_AVX2_FLAG "")
if(LAPJV_ENABLE_AVX2 AND LAPJV_X86)
  if(MSVC)
    check_cxx_compiler_flag("/arch:AVX2" LAPJV_HAS_AVX2_FLAG)
    if(LAPJV_HAS_AVX2_FLAG)
      set(LAPJV_AVX2_FLAG "/arch:AVX2")
    endif()
  else()
    check_cxx_compiler_flag("-mavx2" LAPJV_HAS_AVX2_FLAG)
    if(LAPJV_HAS_AVX2_FLAG)
      set(LAPJV_AVX2_FLAG "-mavx2")
    endif()
  endif()
endif()

add_subdirectory(src)
add_subdirectory(tests)
add_subdirectory(benchmarks)

configure_package_config_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/cmake/lapjvConfig.cmake.in"
  "${CMAKE_CURRENT_BINARY_DIR}/lapjvConfig.cmake"
  INSTALL_DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/lapjv"
)

write_basic_package_version_file(
  "${CMAKE_CURRENT_BINARY_DIR}/lapjvConfigVersion.cmake"
  VERSION "${PROJECT_VERSION}"
  COMPATIBILITY SameMajorVersion
)

install(
  EXPORT lapjvTargets
  FILE lapjvTargets.cmake
  NAMESPACE lapjv::
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/lapjv"
)

install(
  FILES
    "${CMAKE_CURRENT_BINARY_DIR}/lapjvConfig.cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/lapjvConfigVersion.cmake"
  DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/lapjv"
)
