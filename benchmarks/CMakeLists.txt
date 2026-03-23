if(LAPJV_BUILD_BENCHMARKS)
  include(Format)
  find_package(benchmark CONFIG REQUIRED)

  add_executable(lapjv_benchmarks
    bench_lapjv.cpp
  )

  target_link_libraries(lapjv_benchmarks
    PRIVATE
      lapjv::lapjv
      benchmark::benchmark
  )

  if(LAPJV_ENABLE_CLANG_FORMAT)
    Format(lapjv_benchmarks .)
  endif()

  if(LAPJV_ENABLE_CLANG_TIDY)
    set_target_properties(lapjv_benchmarks PROPERTIES CXX_CLANG_TIDY "clang-tidy")
  endif()
endif()
