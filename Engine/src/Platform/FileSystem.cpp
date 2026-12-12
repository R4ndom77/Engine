#include <fstream>
#include <stdexcept>

#include "Platform/FileSystem.h"

namespace Engine::FileSystem {
std::vector<char> ReadFile(const std::filesystem::path &filename) {
    std::ifstream file(filename, std::ios::ate | std::ios::binary);

    if (!file.is_open() || file.tellg() < 0) {
        throw std::runtime_error("Failed to open file: " + filename.string());
    }
    std::vector<char> buffer(file.tellg());
    file.seekg(0, std::ios::beg);
    file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
    return buffer;
}
}
