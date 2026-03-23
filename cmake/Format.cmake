function(Format)
  find_program(CLANG_FORMAT_PATH clang-format)
  if(NOT CLANG_FORMAT_PATH)
    message(WARNING "clang-format not found; skipping format target for ${ARGV0}")
    return()
  endif()

  set(EXTENSIONS h hpp hh c cc cxx cpp)
  set(SOURCE_FILES "")
  set(target ${ARGV0})
  set(EXCLUDE_DIRS "build" ".cache" "vcpkg_installed" "_deps")

  foreach(directory ${ARGN})
    set(DIRECTORY_PATTERNS "")
    foreach(ext ${EXTENSIONS})
      list(APPEND DIRECTORY_PATTERNS "${directory}/*.${ext}")
    endforeach()

    file(GLOB_RECURSE DIRECTORY_FILES FOLLOW_SYMLINKS
      LIST_DIRECTORIES false ${DIRECTORY_PATTERNS}
    )

    foreach(source_file ${DIRECTORY_FILES})
      set(should_exclude FALSE)
      foreach(exclude_dir ${EXCLUDE_DIRS})
        if(source_file MATCHES "/${exclude_dir}/")
          set(should_exclude TRUE)
          break()
        endif()
      endforeach()
      if(NOT should_exclude)
        list(APPEND SOURCE_FILES "${source_file}")
      endif()
    endforeach()
  endforeach()

  set(format_target_name "${target}_format")
  add_custom_target(${format_target_name}
    COMMAND ${CLANG_FORMAT_PATH} -i --style=file ${SOURCE_FILES}
    COMMENT "Formatting source files for ${target}"
  )
  add_dependencies(${target} ${format_target_name})
endfunction()
