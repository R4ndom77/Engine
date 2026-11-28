#include "Platform/FileSystem.h"

namespace Engine::FileSystem {
    std::filesystem::path GetExecutableDir() {
        return std::filesystem::canonical("/proc/self/exe").parent_path();
    }
}
