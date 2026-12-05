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

   // For testing Part 2, this should return a count of 1 map
   /*map = {
       {'.','#','.','.',},
       {'.','.','.','#',},
       {'#','.','.','.',},
       {'.','.','#','.',}
    };*/

    int count1 = 0;
    int count2 = 0;

    std::vector<int> trees;

    // Part 1: Find any straight rectangels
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
                    ++count1;
                }
            }
        }

        // Clear the vector for this row.
        trees.clear();
    }

    // Part 2: Find squares at any rotation
    std::vector<std::vector<int>> all_trees;
    for (int i = 0; i < map.size(); i++)
    {
        for (int j = 0; j < map[i].size(); j++)
        {
            if (map[i][j] == '#')
            {
                all_trees.push_back({i, j});
            }
        }
    }

    // Check if there's a tree at location
    auto is_tree = [&](int r, int c) -> bool
    {
        if (r < 0 || r >= map.size())
        {
            return false;
        }
        if (c < 0 || c >= map[r].size())
        {
            return false;
        }
        return map[r][c] == '#';
    };

    for (int a = 0; a < all_trees.size(); ++a)
    {
        for (int b = 0; b < all_trees.size(); ++b)
        {
            if (a == b)
            {
                continue;
            }

            // Reading point a and point b
            int r1 = all_trees[a][0];
            int c1 = all_trees[a][1];
            int r2 = all_trees[b][0];
            int c2 = all_trees[b][1];

            // Calculate the delta between points
            int dr = r2 - r1;
            int dc = c2 - c1;

            // Rotate 90 degrees
            int r3 = r1 - dc;
            int c3 = c1 + dr;
            int r4 = r2 - dc;
            int c4 = c2 + dr;

            if (is_tree(r3, c3) && is_tree(r4, c4))
            {
                ++count2;
            }
        }
    }

    std::print("Part 1: {}\n", count1);
    std::print("Part 2: {}\n", count2 / 4);

    return 0;
}
