#include <cstdint>
#include <fstream>
#include <iostream>
#include <string>
#include <print>
#include <vector>

int main() {
    std::ifstream file("input.txt");

    if (!file.is_open()) {
        std::cerr << "Error: could not open input.txt\n";
        return 1;
    }
    std::string line;
    std::vector<int> v = {};

    while (std::getline(file, line)) {
        std::print("{}\n", line);
        v.push_back(2);

        //std::cout << line << '\n';
    }

    return 0;
}
