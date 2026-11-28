# --- .NET hosting -------------------------------------------------------------
#
# Provides:
#   DOTNET_EXECUTABLE   the dotnet CLI, used to build the C# projects
#   DOTNET_ROOT         the .NET install folder (where host/, shared/, packs/ live)
#   nethost::nethost    imported static library + headers for hosting .NET
#
# nethost ships with the SDK inside the "app host" pack:
#   <root>/packs/Microsoft.NETCore.App.Host.<rid>/<version>/runtimes/<rid>/native/
# The <rid> is linux-x64 / win-x64 for Microsoft builds, but distro builds may
# use their own (Arch uses arch-x64), so the folder is globbed instead of
# hard-coded.

find_program(DOTNET_EXECUTABLE dotnet REQUIRED)

# /usr/bin/dotnet is usually a symlink into the real install folder.
file(REAL_PATH "${DOTNET_EXECUTABLE}" _dotnet_real)
get_filename_component(DOTNET_ROOT "${_dotnet_real}" DIRECTORY)

file(GLOB _nethost_dirs
    "${DOTNET_ROOT}/packs/Microsoft.NETCore.App.Host.*/*/runtimes/*/native")
if(NOT _nethost_dirs)
    message(FATAL_ERROR "nethost not found under ${DOTNET_ROOT}/packs. Is the .NET SDK installed?")
endif()

# Several SDK versions can be installed side by side: take the newest.
list(SORT _nethost_dirs COMPARE NATURAL ORDER DESCENDING)
list(GET _nethost_dirs 0 NETHOST_DIR)

# Full file names so the static library is chosen over libnethost.so / nethost.dll.
find_library(NETHOST_LIBRARY
    NAMES libnethost.a libnethost.lib
    PATHS "${NETHOST_DIR}"
    NO_DEFAULT_PATH
    REQUIRED
)

add_library(nethost::nethost STATIC IMPORTED GLOBAL)
set_target_properties(nethost::nethost PROPERTIES
    IMPORTED_LOCATION             "${NETHOST_LIBRARY}"
    INTERFACE_INCLUDE_DIRECTORIES "${NETHOST_DIR}"
    # Tells nethost.h we link statically (otherwise it uses dllimport on Windows).
    INTERFACE_COMPILE_DEFINITIONS NETHOST_USE_AS_STATIC
)
# hostfxr is loaded at runtime with dlopen/dlsym (LoadLibrary on Windows).
if(CMAKE_DL_LIBS)
    set_property(TARGET nethost::nethost APPEND PROPERTY
        INTERFACE_LINK_LIBRARIES ${CMAKE_DL_LIBS})
endif()

message(STATUS "nethost: ${NETHOST_DIR}")

# engine_add_dotnet_project(<target> <csproj>)
# Adds a target that runs `dotnet build` on a C# project and puts the output
# (the .dll, its referenced assemblies, .runtimeconfig.json and .deps.json)
# in the shared bin/ folder next to the native executables.
# dotnet build is incremental, so it costs ~1s when nothing changed.
function(engine_add_dotnet_project target csproj)
    add_custom_target(${target} ALL
        COMMAND "${DOTNET_EXECUTABLE}" build "${csproj}"
                --configuration $<IF:$<CONFIG:Debug>,Debug,Release>
                --output "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
                --nologo
                -v quiet
        WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
        COMMENT "Building C# project ${csproj}"
        VERBATIM
    )
endfunction()
