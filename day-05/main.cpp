#include <fstream>
#include <iostream>
#include <print>

int main()
{
    // Open the file
    std::ifstream file("input.txt");

    // Throw an error is the file can't be opened.
    if (!file.is_open()) {
        std::cerr << "Error: could not open input.txt\n";
        return 1;
    }

    std::print("Hello, World!\n");

    return 0;
}
