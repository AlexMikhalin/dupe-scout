#pragma once

#include <filesystem>
#include <string>

namespace dupescout {

class FileHasher {
public:
    std::string hashFile(const std::filesystem::path& path) const;
};

} // namespace dupescout
