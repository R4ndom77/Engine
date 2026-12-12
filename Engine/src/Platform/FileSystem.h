#pragma once

#include <filesystem>
#include <vector>

namespace Engine::FileSystem {
    std::filesystem::path GetExecutableDir();
    std::vector<char> ReadFile(const std::filesystem::path& filename);
}
