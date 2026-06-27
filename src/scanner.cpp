#include "scanner.hpp"

#include <algorithm>
#include <stdexcept>
#include <system_error>
#include <unordered_map>

namespace dupescout {
namespace {

struct FileRecord {
    std::filesystem::path path;
    std::uintmax_t sizeBytes{};
};

using SizeGroups = std::unordered_map<std::uintmax_t, std::vector<std::filesystem::path>>;
using HashGroups = std::unordered_map<std::string, std::vector<std::filesystem::path>>;

bool pathLess(const std::filesystem::path& left, const std::filesystem::path& right)
{
    return left.string() < right.string();
}

std::vector<FileRecord> collectFiles(const ScanOptions& options, std::size_t& skippedFileCount)
{
    std::error_code error;
    const bool exists = std::filesystem::exists(options.rootPath, error);
    if (error || !exists) {
        throw std::invalid_argument("Scan path does not exist: " + options.rootPath.string());
    }

    const bool isDirectory = std::filesystem::is_directory(options.rootPath, error);
    if (error || !isDirectory) {
        throw std::invalid_argument("Scan path is not a directory: " + options.rootPath.string());
    }

    std::vector<FileRecord> files;
    const auto iteratorOptions = std::filesystem::directory_options::skip_permission_denied;

    std::filesystem::recursive_directory_iterator iterator(options.rootPath, iteratorOptions, error);
    std::filesystem::recursive_directory_iterator end;

    while (iterator != end) {
        if (error) {
            ++skippedFileCount;
            error.clear();
            iterator.increment(error);
            continue;
        }

        const auto& entry = *iterator;
        if (entry.is_regular_file(error)) {
            if (error) {
                ++skippedFileCount;
                error.clear();
            } else {
                const auto size = entry.file_size(error);
                if (error) {
                    ++skippedFileCount;
                    error.clear();
                } else if (size >= options.minSizeBytes) {
                    files.push_back({entry.path(), size});
                }
            }
        } else if (error) {
            ++skippedFileCount;
            error.clear();
        }

        iterator.increment(error);
    }

    std::sort(files.begin(), files.end(), [](const FileRecord& left, const FileRecord& right) {
        return pathLess(left.path, right.path);
    });

    return files;
}

SizeGroups groupBySize(const std::vector<FileRecord>& files)
{
    SizeGroups groups;

    for (const auto& file : files) {
        groups[file.sizeBytes].push_back(file.path);
    }

    return groups;
}

void sortDuplicateGroups(std::vector<DuplicateGroup>& groups)
{
    for (auto& group : groups) {
        std::sort(group.files.begin(), group.files.end(), pathLess);
    }

    std::sort(groups.begin(), groups.end(), [](const DuplicateGroup& left, const DuplicateGroup& right) {
        if (left.sizeBytes != right.sizeBytes) {
            return left.sizeBytes > right.sizeBytes;
        }

        if (left.hash != right.hash) {
            return left.hash < right.hash;
        }

        return pathLess(left.files.front(), right.files.front());
    });
}

} // namespace

std::size_t ScanResult::duplicateFileCount() const
{
    std::size_t count = 0;
    for (const auto& group : groups) {
        count += group.files.size();
    }

    return count;
}

std::uintmax_t ScanResult::potentialSpaceToFreeBytes() const
{
    std::uintmax_t bytes = 0;
    for (const auto& group : groups) {
        if (!group.files.empty()) {
            bytes += (group.files.size() - 1) * group.sizeBytes;
        }
    }

    return bytes;
}

DuplicateScanner::DuplicateScanner(const FileHasher& hasher)
    : hasher_(hasher)
{
}

ScanResult DuplicateScanner::scan(const ScanOptions& options) const
{
    ScanResult result;
    const auto files = collectFiles(options, result.skippedFileCount);
    result.scannedFileCount = files.size();

    const auto sizeGroups = groupBySize(files);

    for (const auto& [size, paths] : sizeGroups) {
        if (paths.size() < 2) {
            continue;
        }

        HashGroups hashGroups;
        for (const auto& path : paths) {
            try {
                hashGroups[hasher_.hashFile(path)].push_back(path);
            } catch (const std::runtime_error&) {
                ++result.skippedFileCount;
            }
        }

        for (auto& [hash, duplicatePaths] : hashGroups) {
            if (duplicatePaths.size() > 1) {
                result.groups.push_back({size, hash, std::move(duplicatePaths)});
            }
        }
    }

    sortDuplicateGroups(result.groups);

    return result;
}

} // namespace dupescout
