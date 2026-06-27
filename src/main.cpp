#include "hasher.hpp"
#include "report.hpp"
#include "scanner.hpp"

#include <algorithm>
#include <cctype>
#include <cstdint>
#include <exception>
#include <filesystem>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>
#include <string_view>

namespace {

struct CliOptions {
    dupescout::ScanOptions scanOptions;
    std::optional<std::filesystem::path> jsonOutputPath;
};

void printUsage(std::ostream& output)
{
    output << "Usage:\n";
    output << "  dupe-scout scan <path> [--min-size <size>] [--json <report.json>]\n\n";
    output << "Examples:\n";
    output << "  dupe-scout scan ~/Downloads --json report.json\n";
    output << "  dupe-scout scan C:\\Users\\Alex\\Downloads --min-size 1MB\n\n";
    output << "Size units: B, KB, MB, GB, TB. Binary units KiB, MiB, GiB, TiB are also accepted.\n";
}

std::string toUpper(std::string value)
{
    std::transform(value.begin(), value.end(), value.begin(), [](unsigned char character) {
        return static_cast<char>(std::toupper(character));
    });

    return value;
}

std::uintmax_t unitMultiplier(std::string unit)
{
    unit = toUpper(std::move(unit));

    if (unit.empty() || unit == "B") {
        return 1;
    }
    if (unit == "KB" || unit == "KIB") {
        return 1024ull;
    }
    if (unit == "MB" || unit == "MIB") {
        return 1024ull * 1024ull;
    }
    if (unit == "GB" || unit == "GIB") {
        return 1024ull * 1024ull * 1024ull;
    }
    if (unit == "TB" || unit == "TIB") {
        return 1024ull * 1024ull * 1024ull * 1024ull;
    }

    throw std::invalid_argument("Unknown size unit: " + unit);
}

std::uintmax_t parseSize(std::string_view value)
{
    const auto unitStart = std::find_if(value.begin(), value.end(), [](unsigned char character) {
        return std::isalpha(character) != 0;
    });

    const std::string numberPart(value.begin(), unitStart);
    const std::string unitPart(unitStart, value.end());

    if (numberPart.empty()) {
        throw std::invalid_argument("Size value is missing a number");
    }

    std::size_t parsedLength = 0;
    double number = 0.0;

    try {
        number = std::stod(numberPart, &parsedLength);
    } catch (const std::exception&) {
        throw std::invalid_argument("Invalid size value: " + std::string(value));
    }

    if (parsedLength != numberPart.size() || number < 0.0) {
        throw std::invalid_argument("Invalid size value: " + std::string(value));
    }

    return static_cast<std::uintmax_t>(number * static_cast<double>(unitMultiplier(unitPart)));
}

std::optional<CliOptions> parseArguments(int argc, char* argv[])
{
    if (argc < 2) {
        throw std::invalid_argument("Command is missing");
    }

    const std::string command = argv[1];
    if (command == "--help" || command == "-h") {
        return std::nullopt;
    }

    if (command != "scan") {
        throw std::invalid_argument("Unknown command: " + command);
    }

    if (argc < 3) {
        throw std::invalid_argument("Scan path is missing");
    }

    CliOptions options;
    options.scanOptions.rootPath = argv[2];

    for (int index = 3; index < argc; ++index) {
        const std::string argument = argv[index];

        if (argument == "--json") {
            if (index + 1 >= argc) {
                throw std::invalid_argument("--json requires an output path");
            }
            options.jsonOutputPath = std::filesystem::path(argv[++index]);
        } else if (argument == "--min-size") {
            if (index + 1 >= argc) {
                throw std::invalid_argument("--min-size requires a size value");
            }
            options.scanOptions.minSizeBytes = parseSize(argv[++index]);
        } else if (argument == "--help" || argument == "-h") {
            return std::nullopt;
        } else {
            throw std::invalid_argument("Unknown option: " + argument);
        }
    }

    return options;
}

} // namespace

int main(int argc, char* argv[])
{
    try {
        const auto options = parseArguments(argc, argv);
        if (!options.has_value()) {
            printUsage(std::cout);
            return 0;
        }

        const dupescout::FileHasher hasher;
        const dupescout::DuplicateScanner scanner(hasher);
        const auto result = scanner.scan(options->scanOptions);

        std::cout << dupescout::renderTextReport(result);

        if (options->jsonOutputPath.has_value()) {
            dupescout::writeJsonReport(result, *options->jsonOutputPath);
        }

        return 0;
    } catch (const std::invalid_argument& error) {
        std::cerr << "Error: " << error.what() << "\n\n";
        printUsage(std::cerr);
        return 1;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << "\n";
        return 2;
    }
}
