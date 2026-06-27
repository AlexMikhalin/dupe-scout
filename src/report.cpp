#include "report.hpp"

#include <array>
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace dupescout {
namespace {

std::string jsonEscape(const std::string& value)
{
    std::ostringstream output;

    for (const char character : value) {
        switch (character) {
        case '"':
            output << "\\\"";
            break;
        case '\\':
            output << "\\\\";
            break;
        case '\b':
            output << "\\b";
            break;
        case '\f':
            output << "\\f";
            break;
        case '\n':
            output << "\\n";
            break;
        case '\r':
            output << "\\r";
            break;
        case '\t':
            output << "\\t";
            break;
        default:
            if (static_cast<unsigned char>(character) < 0x20) {
                output << "\\u" << std::hex << std::setw(4) << std::setfill('0')
                       << static_cast<int>(static_cast<unsigned char>(character));
            } else {
                output << character;
            }
            break;
        }
    }

    return output.str();
}

} // namespace

std::string formatBytes(std::uintmax_t bytes)
{
    constexpr double Unit = 1024.0;
    const std::array<const char*, 5> units = {"B", "KB", "MB", "GB", "TB"};

    double value = static_cast<double>(bytes);
    std::size_t unitIndex = 0;

    while (value >= Unit && unitIndex + 1 < units.size()) {
        value /= Unit;
        ++unitIndex;
    }

    std::ostringstream output;
    if (unitIndex == 0) {
        output << bytes << ' ' << units[unitIndex];
    } else {
        output << std::fixed << std::setprecision(1) << value << ' ' << units[unitIndex];
    }

    return output.str();
}

std::string renderTextReport(const ScanResult& result)
{
    std::ostringstream output;

    output << "Scanned: " << result.scannedFileCount << " files\n";
    if (result.skippedFileCount > 0) {
        output << "Skipped: " << result.skippedFileCount << " files\n";
    }
    output << "Duplicates found: " << result.duplicateFileCount() << " files\n";
    output << "Potential space to free: " << formatBytes(result.potentialSpaceToFreeBytes()) << "\n\n";

    if (result.groups.empty()) {
        output << "No duplicate files found.\n";
        return output.str();
    }

    for (std::size_t index = 0; index < result.groups.size(); ++index) {
        const auto& group = result.groups[index];

        output << "Group #" << index + 1 << "\n";
        output << "  size: " << formatBytes(group.sizeBytes) << "\n";
        output << "  hash: " << group.hash << "\n";
        output << "  files:\n";

        for (const auto& file : group.files) {
            output << "    " << file.string() << "\n";
        }

        if (index + 1 < result.groups.size()) {
            output << "\n";
        }
    }

    return output.str();
}

std::string renderJsonReport(const ScanResult& result)
{
    std::ostringstream output;

    output << "{\n";
    output << "  \"scannedFiles\": " << result.scannedFileCount << ",\n";
    output << "  \"skippedFiles\": " << result.skippedFileCount << ",\n";
    output << "  \"duplicateFiles\": " << result.duplicateFileCount() << ",\n";
    output << "  \"potentialSpaceToFreeBytes\": " << result.potentialSpaceToFreeBytes() << ",\n";
    output << "  \"groups\": [\n";

    for (std::size_t groupIndex = 0; groupIndex < result.groups.size(); ++groupIndex) {
        const auto& group = result.groups[groupIndex];

        output << "    {\n";
        output << "      \"sizeBytes\": " << group.sizeBytes << ",\n";
        output << "      \"hash\": \"" << jsonEscape(group.hash) << "\",\n";
        output << "      \"files\": [\n";

        for (std::size_t fileIndex = 0; fileIndex < group.files.size(); ++fileIndex) {
            output << "        \"" << jsonEscape(group.files[fileIndex].string()) << "\"";
            if (fileIndex + 1 < group.files.size()) {
                output << ',';
            }
            output << "\n";
        }

        output << "      ]\n";
        output << "    }";
        if (groupIndex + 1 < result.groups.size()) {
            output << ',';
        }
        output << "\n";
    }

    output << "  ]\n";
    output << "}\n";

    return output.str();
}

void writeJsonReport(const ScanResult& result, const std::filesystem::path& outputPath)
{
    std::ofstream output(outputPath, std::ios::binary);
    if (!output) {
        throw std::runtime_error("Unable to open JSON report for writing: " + outputPath.string());
    }

    output << renderJsonReport(result);
}

} // namespace dupescout
