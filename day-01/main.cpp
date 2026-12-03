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
    std::int16_t number;
    std::vector<int> v = {};

    while (std::getline(file, line)) {
        // convert the string to Int.
        number = stoi(line);

        //add number to the array.
        v.push_back(number);

        std::print("{}\n", number);

    }

    return 0;
}
