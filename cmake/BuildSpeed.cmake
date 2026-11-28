# Optional build accelerators: used automatically when installed.

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    message(STATUS "Using ccache: ${CCACHE_PROGRAM}")
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

find_program(MOLD_PROGRAM mold)
if(MOLD_PROGRAM)
    message(STATUS "Using mold linker: ${MOLD_PROGRAM}")
    if(CMAKE_VERSION VERSION_GREATER_EQUAL 3.29)
        set(CMAKE_LINKER_TYPE MOLD)
    else()
        # CMAKE_LINKER_TYPE is new in 3.29; older versions pass the flag directly.
        add_link_options(-fuse-ld=mold)
    endif()
endif()
