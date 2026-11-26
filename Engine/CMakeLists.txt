add_library(Engine SHARED
        src/Engine.cpp
        include/Engine/Log.h
        src/Core/Log.cpp
        src/Platform/Window.h
        src/Platform/Window.cpp
        src/Renderer/Renderer.h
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
target_compile_definitions(Engine PRIVATE VULKAN_HPP_NO_STRUCT_CONSTRUCTORS)
engine_set_warnings(Engine)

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
