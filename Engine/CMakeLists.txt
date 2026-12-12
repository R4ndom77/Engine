add_library(Engine SHARED
        src/Engine.cpp
        include/Engine/Log.h
        src/Core/Log.cpp
        include/Engine/Window.h
        src/Platform/Window.cpp
        include/Engine/Renderer.h
        src/Renderer/Renderer.cpp
        src/Platform/GLFW/DesktopWindow.h
        src/Platform/GLFW/DesktopWindow.cpp
        src/Events/Event.h
        src/Renderer/Vulkan/VulkanDevice.h
        src/Renderer/Vulkan/VulkanInstance.h
        src/Renderer/Vulkan/VulkanSurface.h
        src/Renderer/Vulkan/VulkanInstance.cpp
        src/Renderer/Vulkan/VulkanSurface.cpp
        src/Renderer/Vulkan/VulkanConfig.h
        src/Core/Assert.h
        src/Renderer/Vulkan/VulkanDevice.cpp
        src/Renderer/Vulkan/VulkanSwapchain.cpp
        src/Renderer/Vulkan/VulkanSwapchain.h
        src/Renderer/Vulkan/VulkanFrame.cpp
        src/Renderer/Vulkan/VulkanFrame.h
        src/Renderer/Vulkan/VulkanBuffer.cpp
        src/Renderer/Vulkan/VulkanBuffer.h
        include/Engine/Handle.h
        src/Core/ResourcePool.h
        include/Engine/Mesh.h
        src/Renderer/Vulkan/VulkanMesh.h
        src/Scripting/ScriptHost.h
        src/Scripting/ScriptHost.cpp
        src/Platform/FileSystem.h
        include/Engine/Global.h
        src/Renderer/Vulkan/VulkanPipeline.h
        src/Renderer/Vulkan/VulkanPipeline.cpp
        src/Platform/FileSystem.cpp
)
add_library(Engine::Engine ALIAS Engine)

# Platform-specific implementations of the interfaces in src/Platform/.
# Each platform compiles only its own files; the shared header stays the same.
if(CMAKE_SYSTEM_NAME STREQUAL "Linux")
    target_sources(Engine PRIVATE src/Platform/Linux/LinuxFileSystem.cpp)
    # Shared libraries on Linux may have undefined symbols by default, which
    # turns a missing definition into a "symbol lookup error" at startup.
    # This makes it a link error instead (Windows already behaves this way).
    target_link_options(Engine PRIVATE LINKER:--no-undefined)
else()
    # Only Linux is implemented so far. Porting means adding a
    # src/Platform/<Platform>/ folder and a branch here.
    message(FATAL_ERROR "Unsupported platform: ${CMAKE_SYSTEM_NAME}. Only Linux is supported for now.")
endif()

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
    PRIVATE Vulkan::Vulkan glfw spdlog::spdlog nethost::nethost
)
target_compile_definitions(Engine PRIVATE VULKAN_HPP_NO_STRUCT_CONSTRUCTORS)
engine_set_warnings(Engine)

# --- Bindings -----------------------------------------------------------------
# The glue C# calls into. Compiled as its own OBJECT library so its include path
# can be restricted to the public API (include/ + Math): an #include of anything
# in src/ fails to compile here. The object files are linked straight into
# libEngine.so, so the bindings can call internal-but-public-header functions
# without ENGINE_EXPORT.
add_library(EngineBindings OBJECT
        Bindings/NativeApi.h
        Bindings/NativeApi.cpp
)
target_include_directories(EngineBindings PRIVATE include ${CMAKE_CURRENT_BINARY_DIR}/include)
target_link_libraries(EngineBindings PRIVATE Engine::Math)
# Same settings as code compiled directly into Engine: these objects end up in a
# shared library (hidden symbols; PIC is on project-wide), and Engine_EXPORTS
# makes ENGINE_EXPORT mean "export" rather than "import" (matters on Windows).
target_compile_definitions(EngineBindings PRIVATE Engine_EXPORTS)
set_target_properties(EngineBindings PROPERTIES
    CXX_VISIBILITY_PRESET hidden
    VISIBILITY_INLINES_HIDDEN ON
)
engine_set_warnings(EngineBindings)

# Links the objects into Engine, and lets internal code (ScriptHost) write
# #include "Bindings/NativeApi.h".
target_link_libraries(Engine PRIVATE EngineBindings)
target_include_directories(Engine PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})

# Compiles each shaders/*.slang to bin/shaders/<name>.spv next to the executables.
# Every shader is expected to define both a vertMain and a fragMain entry point.
file(GLOB ENGINE_SHADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/shaders/*.slang)
set(SHADER_OUTPUT_DIR ${CMAKE_BINARY_DIR}/bin/shaders)
set(SHADER_OUTPUTS)

foreach(shader ${ENGINE_SHADERS})
    get_filename_component(name ${shader} NAME_WE)
    set(output ${SHADER_OUTPUT_DIR}/${name}.spv)
    add_custom_command(
        OUTPUT  ${output}
        COMMAND ${CMAKE_COMMAND} -E make_directory ${SHADER_OUTPUT_DIR}
        COMMAND ${SLANGC_EXECUTABLE} ${shader}
                -target spirv -profile spirv_1_4 -emit-spirv-directly
                -fvk-use-entrypoint-name -entry vertMain -entry fragMain
                -o ${output}
        DEPENDS ${shader}
        COMMENT "Compiling shader ${name}.slang"
        VERBATIM
    )
    list(APPEND SHADER_OUTPUTS ${output})
endforeach()

add_custom_target(EngineShaders DEPENDS ${SHADER_OUTPUTS})
add_dependencies(Engine EngineShaders)
