include(FetchContent)

# --- Engine dependencies ------------------------------------------------------

# Vulkan comes from the system (Linux packages or the LunarG SDK).
# The minimum is the header version the engine is developed against, so code
# that compiles here compiles everywhere. Vulkan-Hpp changes between versions
# (e.g. older raii handles don't convert implicitly to plain handles), so older
# headers fail with confusing errors. Bump this when updating the SDK locally.
# This is the header version, not the driver's: the GPU only needs Vulkan 1.3.
set(ENGINE_VULKAN_MIN_VERSION 1.4.363)
find_package(Vulkan ${ENGINE_VULKAN_MIN_VERSION} REQUIRED)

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
