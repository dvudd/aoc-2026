#include <fstream>
#include <iostream>
#include <string>
#include <print>
#include <vector>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>
#include <sstream>
#include <queue>

std::map<int, std::vector<int>> lights;

std::map<int, int> bfs(int start)
{
    std::map<int, int> distance;
    std::queue<int> queue;

    distance[start] = 0;
    queue.push(start);

    while (!queue.empty())
    {
        int current = queue.front();
        queue.pop();

        for (int neighbour : lights[current])
        {
            if (distance.find(neighbour) == distance.end())
            {
                distance[neighbour] = distance[current] + 1;
                queue.push(neighbour);
            }
        }
    }

    return distance;
}

int main() {
    std::string line;

    // Open the file
    std::ifstream file("input.txt");

    // Throw an error is the file can't be opened.
    if (!file.is_open()) {
        std::cerr << "Error: could not open input.txt\n";
        return 1;
    }

    // Read the file line by line, remove dashes and map its connections.
    while (std::getline(file, line))
    {
        char dash = line.find('-');
        int light = std::stoi(line.substr(0, '-'));
        std::string connections = line.substr(dash + 1);
        std::stringstream ss(connections);
        std::string connected;

        while (std::getline(ss, connected, ','))
        {
            lights[light].push_back(stoi(connected));
            lights[stoi(connected)].push_back(light);
        }

    }

    // Part 1: Find the middle light.
    int part1 = 0;
    std::vector<int> corners;
    for (const auto& [light, connections] : lights)
    {
        if (connections.size() == 2)
        {
            corners.push_back(light);
        }
    }

    // Calculate distances from each corner
    std::vector<std::map<int, int>> distances;
    for (int corner : corners)
    {
        distances.push_back(bfs(corner));
    }

    // Find the light equally far from every corner
    for (const auto& [light, connections] : lights)
    {
        int expected_distance = distances[0][light];
        bool is_middle = true;
        for (const auto& distance : distances)
        {
            if (distance.at(light) != expected_distance)
            {
                is_middle = false;
                break;
            }
        }

        if (is_middle)
        {
            part1 = light;
        }
    }

    std::print("Part 1: {}\n", part1);

    return 0;
}
