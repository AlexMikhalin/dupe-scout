#include "hasher.hpp"
#include "test_support.hpp"

#include <filesystem>

void runHasherTests()
{
    const auto root = testRoot("hasher");
    const auto first = root / "first.txt";
    const auto second = root / "second.txt";
    const auto different = root / "different.txt";

    writeTestFile(first, "same content");
    writeTestFile(second, "same content");
    writeTestFile(different, "different content");

    const dupescout::FileHasher hasher;

    REQUIRE(hasher.hashFile(first) == hasher.hashFile(second));
    REQUIRE(hasher.hashFile(first) != hasher.hashFile(different));

    std::filesystem::remove_all(root);
}
