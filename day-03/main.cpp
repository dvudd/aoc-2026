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

    // For testing Part 1, this should return a count of 1 map
   /*map = {
        {'#','#','.','#',},
        {'.','.','.','.',},
        {'.','.','.','.',},
        {'#','.','.','#',}
    };*/

    int count = 0;

    std::vector<int> trees;

    // Read one Row in a time
    for (int i = 0; i < map.size(); i++)
    {
        // Read one Column at a time
        for (int j = 0; j < map[i].size(); j++)
        {
            // Look for a tree and save its coords
            if (map[i][j] == '#')
            {
                trees.push_back(j);
            }
        }

        // Check if there's a rectangle with a tree in each corner.
        for (int x = 0; x < trees.size(); x++)
        {
            int left = trees[x];
            // Calculate the size of the rectangle
            for (int z = 0; z < x; ++z)
            {
                int right = trees[z];
                int distance = right - left;
                int y = i + distance;

                // Check corners for trees
                if (y < map.size() && right < map[y].size() && map[y][left] == '#' && map[y][right] == '#')
                {
                    ++count;
                }
            }
        }

        // Clear the vector for this row.
        trees.clear();
    }

    std::print("Total number of maps: {}\n", count);

    return 0;
}
