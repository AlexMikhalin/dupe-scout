#pragma once

#include "scanner.hpp"

#include <filesystem>
#include <string>

namespace dupescout {

std::string formatBytes(std::uintmax_t bytes);
std::string renderTextReport(const ScanResult& result);
std::string renderJsonReport(const ScanResult& result);
void writeJsonReport(const ScanResult& result, const std::filesystem::path& outputPath);

} // namespace dupescout
