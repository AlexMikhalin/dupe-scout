#include "test_support.hpp"

#include <exception>
#include <iostream>

void runHasherTests();
void runScannerTests();

int main()
{
    try {
        runHasherTests();
        runScannerTests();
        std::cout << "All tests passed\n";
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
