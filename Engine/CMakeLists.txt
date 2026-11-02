add_library(Engine SHARED
    src/Engine.cpp
        include/Engine/Log.h
        src/Log.cpp
        include/Engine/Window.h
        src/Window.cpp
)
add_library(Engine::Engine ALIAS Engine)

# Only functions marked ENGINE_EXPORT are visible outside the library. This is
# the default on Windows; hiding symbols on Linux too means a missing export
# fails here instead of only on Windows.
set_target_properties(Engine PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)

# Generates Engine/Export.h with the ENGINE_EXPORT macro.
include(GenerateExportHeader)
generate_export_header(Engine
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/include/Engine/Export.h
)

target_include_directories(Engine
    PUBLIC  include ${CMAKE_CURRENT_BINARY_DIR}/include
    PRIVATE src
)
target_link_libraries(Engine
    PUBLIC  Engine::Math
    PRIVATE Vulkan::Vulkan glfw spdlog::spdlog
)
engine_set_warnings(Engine)
