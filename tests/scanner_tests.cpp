#include "scanner.hpp"
#include "test_support.hpp"

#include <filesystem>

void runScannerTests()
{
    const auto root = testRoot("scanner");
    const auto duplicateContent = std::string("duplicate content");

    writeTestFile(root / "a.txt", duplicateContent);
    writeTestFile(root / "nested" / "a-copy.txt", duplicateContent);
    writeTestFile(root / "unique.txt", "unique content");
    writeTestFile(root / "small.txt", "x");

    const dupescout::FileHasher hasher;
    const dupescout::DuplicateScanner scanner(hasher);

    dupescout::ScanOptions options;
    options.rootPath = root;
    options.minSizeBytes = 2;

    const auto result = scanner.scan(options);

    REQUIRE(result.scannedFileCount == 3);
    REQUIRE(result.skippedFileCount == 0);
    REQUIRE(result.groups.size() == 1);
    REQUIRE(result.duplicateFileCount() == 2);
    REQUIRE(result.groups[0].files.size() == 2);
    REQUIRE(result.groups[0].sizeBytes == duplicateContent.size());
    REQUIRE(result.potentialSpaceToFreeBytes() == duplicateContent.size());

    std::filesystem::remove_all(root);
}
