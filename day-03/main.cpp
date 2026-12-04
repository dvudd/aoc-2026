#include <fstream>
#include <iostream>
#include <print>
#include <vector>

int main()
{
    // Open the file
    std::ifstream file("input.txt");

    // Throw an error is the file can't be opened.
    if (!file.is_open()) {
        std::cerr << "Error: could not open input.txt\n";
        return 1;
    }

    // Initialize a 2D array
    std::vector<std::vector<char>> map;

    // Read the contents of the file into a string
    std::string line;
    while (std::getline(file, line))
    {
        // Add every character into a vector
        std::vector<char> row;
        for (char entry : line)
        {
            row.push_back(entry);
        }
        // add that row into the 2D array
        map.push_back(row);
    }

    // DEBUG: print the first row
    for (int i = 0; i < map[0].size(); i++)
    {
        std::print("{}", map[0][i]);
    }

    return 0;
}
