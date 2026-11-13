include(FetchContent)

# --- Engine dependencies ------------------------------------------------------

# Vulkan comes from the system (Linux packages or the LunarG SDK on Windows).
find_package(Vulkan REQUIRED)

# slangc compiles the engine's Slang shaders to SPIR-V. It ships with the LunarG
# SDK; on Arch-based distros it is the shader-slang package (not "slang").
find_program(SLANGC_EXECUTABLE slangc REQUIRED)

# Uses an installed GLFW if available, otherwise downloads it.
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS    OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS     OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
    glfw3
    GIT_REPOSITORY https://github.com/glfw/glfw.git
    GIT_TAG        3.4
    GIT_SHALLOW    TRUE
    FIND_PACKAGE_ARGS 3.4
)

# Uses an installed spdlog if available, otherwise downloads it.
FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG        v1.15.0
    GIT_SHALLOW    TRUE
    FIND_PACKAGE_ARGS 1.15
)

FetchContent_MakeAvailable(glfw3 spdlog)

# --- Test dependencies --------------------------------------------------------

if(ENGINE_BUILD_TESTS)
    # Uses an installed Catch2 if available, otherwise downloads it.
    FetchContent_Declare(
        Catch2
        GIT_REPOSITORY https://github.com/catchorg/Catch2.git
        GIT_TAG        v3.8.1
        GIT_SHALLOW    TRUE
        FIND_PACKAGE_ARGS 3
    )
    FetchContent_MakeAvailable(Catch2)

    if(NOT COMMAND catch_discover_tests)
        list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
        include(Catch)
    endif()
endif()
