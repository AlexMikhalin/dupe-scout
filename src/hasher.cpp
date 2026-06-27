#include "hasher.hpp"

#include <array>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace dupescout {
namespace {

constexpr std::uint64_t FnvOffsetBasis = 14695981039346656037ull;
constexpr std::uint64_t FnvPrime = 1099511628211ull;
constexpr std::size_t BufferSize = 64 * 1024;

std::string toHex(std::uint64_t value)
{
    std::ostringstream output;
    output << std::hex << std::setfill('0') << std::setw(16) << value;
    return output.str();
}

} // namespace

std::string FileHasher::hashFile(const std::filesystem::path& path) const
{
    std::ifstream file(path, std::ios::binary);
    if (!file) {
        throw std::runtime_error("Unable to open file for hashing: " + path.string());
    }

    std::array<char, BufferSize> buffer{};
    std::uint64_t hash = FnvOffsetBasis;

    while (file) {
        file.read(buffer.data(), static_cast<std::streamsize>(buffer.size()));
        const auto bytesRead = file.gcount();

        for (std::streamsize index = 0; index < bytesRead; ++index) {
            hash ^= static_cast<unsigned char>(buffer[static_cast<std::size_t>(index)]);
            hash *= FnvPrime;
        }
    }

    if (file.bad()) {
        throw std::runtime_error("Unable to read file for hashing: " + path.string());
    }

    return toHex(hash);
}

} // namespace dupescout
