#pragma once

#include "hasher.hpp"

#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace dupescout {

struct DuplicateGroup {
    std::uintmax_t sizeBytes{};
    std::string hash;
    std::vector<std::filesystem::path> files;
};

struct ScanOptions {
    std::filesystem::path rootPath;
    std::uintmax_t minSizeBytes{};
};

struct ScanResult {
    std::size_t scannedFileCount{};
    std::size_t skippedFileCount{};
    std::vector<DuplicateGroup> groups;

    [[nodiscard]] std::size_t duplicateFileCount() const;
    [[nodiscard]] std::uintmax_t potentialSpaceToFreeBytes() const;
};

class DuplicateScanner {
public:
    explicit DuplicateScanner(const FileHasher& hasher);

    ScanResult scan(const ScanOptions& options) const;

private:
    const FileHasher& hasher_;
};

} // namespace dupescout
