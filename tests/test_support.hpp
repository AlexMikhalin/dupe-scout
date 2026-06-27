#pragma once

#include <filesystem>
#include <fstream>
#include <stdexcept>
#include <string>

class TestFailure : public std::runtime_error {
public:
    explicit TestFailure(const std::string& message)
        : std::runtime_error(message)
    {
    }
};

inline void require(bool condition, const std::string& message, const char* file, int line)
{
    if (!condition) {
        throw TestFailure(std::string(file) + ":" + std::to_string(line) + " " + message);
    }
}

#define REQUIRE(condition) require((condition), #condition, __FILE__, __LINE__)

inline void writeTestFile(const std::filesystem::path& path, const std::string& content)
{
    std::filesystem::create_directories(path.parent_path());

    std::ofstream output(path, std::ios::binary);
    if (!output) {
        throw TestFailure("Unable to create test file: " + path.string());
    }

    output << content;
}

inline std::filesystem::path testRoot(const std::string& name)
{
    const auto path = std::filesystem::temp_directory_path() / "dupe-scout-tests" / name;
    std::filesystem::remove_all(path);
    std::filesystem::create_directories(path);
    return path;
}
