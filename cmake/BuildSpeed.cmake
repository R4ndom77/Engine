# Optional build accelerators: used automatically when installed.

find_program(CCACHE_PROGRAM ccache)
if(CCACHE_PROGRAM)
    message(STATUS "Using ccache: ${CCACHE_PROGRAM}")
    set(CMAKE_CXX_COMPILER_LAUNCHER ${CCACHE_PROGRAM})
endif()

find_program(MOLD_PROGRAM mold)
if(MOLD_PROGRAM)
    message(STATUS "Using mold linker: ${MOLD_PROGRAM}")
    set(CMAKE_LINKER_TYPE MOLD)
endif()
