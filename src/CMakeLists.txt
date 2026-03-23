include(Format)

add_library(lapjv INTERFACE)
add_library(lapjv::lapjv ALIAS lapjv)

target_include_directories(lapjv
  INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
    $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
)

target_compile_features(lapjv INTERFACE cxx_std_${CMAKE_CXX_STANDARD})
target_compile_options(lapjv
  INTERFACE
    ${LAPJV_WARNING_FLAGS}
    ${LAPJV_OPENMP_SIMD_FLAG}
    ${LAPJV_AVX2_FLAG}
)

if(LAPJV_ENABLE_AVX2 AND LAPJV_X86 AND LAPJV_AVX2_FLAG)
  target_compile_definitions(lapjv INTERFACE LAPJV_ENABLE_AVX2_INTRINSICS=1)
endif()

if(LAPJV_ENABLE_EIGEN_ADAPTER)
  find_package(Eigen3 CONFIG REQUIRED)
  add_library(lapjv_eigen INTERFACE)
  add_library(lapjv::lapjv_eigen ALIAS lapjv_eigen)
  target_link_libraries(lapjv_eigen INTERFACE lapjv Eigen3::Eigen)
  target_include_directories(lapjv_eigen
    INTERFACE
      $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/../include>
      $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
  )
endif()

if(PROJECT_IS_TOP_LEVEL)
  add_custom_target(lapjv_compile_commands_symlink ALL
    COMMAND ${CMAKE_COMMAND} -E create_symlink
            "${CMAKE_SOURCE_DIR}/build/compile_commands.json"
            "${CMAKE_SOURCE_DIR}/compile_commands.json"
    VERBATIM
  )
endif()

install(
  TARGETS lapjv
  EXPORT lapjvTargets
)

if(TARGET lapjv_eigen)
  install(
    TARGETS lapjv_eigen
    EXPORT lapjvTargets
  )
endif()

install(
  DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../include/lapjv"
  DESTINATION "${CMAKE_INSTALL_INCLUDEDIR}"
)

if(LAPJV_ENABLE_CLANG_FORMAT)
  Format(lapjv ${CMAKE_CURRENT_SOURCE_DIR}/../include ${CMAKE_CURRENT_SOURCE_DIR})
endif()

if(LAPJV_ENABLE_CLANG_TIDY)
  set_target_properties(lapjv PROPERTIES CXX_CLANG_TIDY "clang-tidy")
  if(TARGET lapjv_eigen)
    set_target_properties(lapjv_eigen PROPERTIES CXX_CLANG_TIDY "clang-tidy")
  endif()
endif()
