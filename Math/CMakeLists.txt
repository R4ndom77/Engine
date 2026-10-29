add_library(Math INTERFACE
        include/Math/Common.h
        include/Math/Math.h
        include/Math/Vector.h)
add_library(Engine::Math ALIAS Math)

target_include_directories(Math INTERFACE include)
target_compile_features(Math INTERFACE cxx_std_23)

if(ENGINE_BUILD_TESTS)
    add_subdirectory(tests)
endif()
