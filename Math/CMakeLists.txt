# Header-only math library. No dependencies on the rest of the engine.
add_library(Math INTERFACE)
add_library(Engine::Math ALIAS Math)

target_include_directories(Math INTERFACE include)

# List the headers so IDEs know they belong to this target.
target_sources(Math INTERFACE
    FILE_SET HEADERS
    BASE_DIRS include
    FILES
        include/Math/Common.h
        include/Math/Math.h
)
target_compile_features(Math INTERFACE cxx_std_23)

if(ENGINE_BUILD_TESTS)
    add_subdirectory(tests)
endif()
