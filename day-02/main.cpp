#include <fstream>
#include <iostream>
#include <print>
#include <vector>
#include <algorithm>

int main() {
    // Open the file
    std::ifstream file("input.txt");

    // Throw an error is the file can't be opened.
    if (!file.is_open()) {
        std::cerr << "Error: could not open input.txt\n";
        return 1;
    }

    // Read the contents of the file into a string
    std::string program;
    std::getline(file, program);

    /*
    The waypoints appear in a repeating pattern of six colors:
    red (r), orange (o), yellow (y), green (g), blue (b), and violet (v).
    The robot starts at a red waypoint.
    */
    std::vector waypoints = {'r', 'o', 'y', 'g', 'b', 'v'};

    // For part 2: rearrange the program in the least inefficent way.
    const std::string order = "rvbgyo";
    std::sort(program.begin(), program.end(), [&order](char a, char b) {
            return order.find(a) < order.find(b);
        });

    // Keep track of the robots position and how many steps its taken.
    int pos = 1;
    int steps = 0;

    // Iterate through the program
    for (int i = 0; i < program.size(); i++)
    {
        // Check if the robot is on the correct waypoint
        while (true)
        {
            if (program[i] == waypoints[pos])
            {
                steps++;
                pos++;
                if (pos > 5)
                {
                    pos = 0;
                }
                break;
            }
            // If not, move to the next waypoint
            else
            {
                steps++;
                pos++;
                if (pos > 5)
                {
                    pos = 0;
                }
            }
        }
    }

    // Print total steps taken
    std::print("Steps taken: {}\n", steps);

    return 0;
}
