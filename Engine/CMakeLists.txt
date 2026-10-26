add_library(Engine SHARED
    src/Engine.cpp
)
add_library(Engine::Engine ALIAS Engine)

target_include_directories(Engine PUBLIC include PRIVATE src)
target_link_libraries(Engine PUBLIC Engine::Math)
engine_set_warnings(Engine)
