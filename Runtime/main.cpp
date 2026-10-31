#include "Engine/Engine.h"
#include "Engine/Log.h"

int main() {
    Engine::Log::Init();

    Engine::Run();

    RUNTIME_INFO("Shutting down...");

    Engine::Log::Shutdown();

    return 0;
}
