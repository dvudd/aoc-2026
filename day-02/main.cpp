#include <iostream>
#include <print>
#include <vector>

int main() {
    /*
    The waypoints appear in a repeating pattern of six colors:
    red (r), orange (o), yellow (y), green (g), blue (b), and violet (v).
    The robot starts at a red waypoint.
    */
    std::vector waypoints = {'r', 'o', 'y', 'g', 'b', 'v'};

    std::string program = "roygbv";
    int programSize = program.size();

    int pos = 0;
    int steps = 0;

    for (int i = 0; i < programSize; i++)
    {
        for (const char& position : waypoints)
        {
            if (position == program[i])
            {
                std::print("loop {} step {}: {} is equal to {}\n", i, steps, program[i], position);
                steps++;
                break;
            }
            else {
                std::print("loop {} step {}: {} is NOT equal to {}\n", i, steps, program[i], position);
                steps++;
            }
        }
    }

    std::print("Steps taken: {}\n", steps);

    return 0;
}
