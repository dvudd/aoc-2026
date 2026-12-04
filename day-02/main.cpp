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

    std::string program = "obbvb";
    int programSize = program.size();

    int pos = 0;
    int steps = 0;

    for (int i = 0; i < programSize; i++)
    {
        for (const char& position : program)
        {
            std::print("step: {} ", steps);
            if (position == waypoints[pos])
            {
                std::print("loop {} pos {}: {} == {}\n", i, pos, position, waypoints[pos]);
                break;
            }
            else
            {
                std::print("loop {} pos {}: {} != {}\n", i, pos, position, waypoints[pos]);
                steps++;
            }
        }

        pos++;

        if (pos > programSize)
        {
            pos = 0;
        }

    }

    std::print("Steps taken: {}\n", steps);
    std::print("Program Length: {}\n", programSize);

    return 0;
}
