#include <fstream>
#include <iostream>
#include <string>
#include <print>
#include <vector>
#include <map>
#include <algorithm>

int main() {
    std::string line;
    std::map<int, int> list;
    int value;

    // Open the file
    std::ifstream file("input.txt");

    // Throw an error is the file can't be opened.
    if (!file.is_open()) {
        std::cerr << "Error: could not open input.txt\n";
        return 1;
    }

    // Read the file line by line and add its value to the map.
    // If the value already is in the list then add it's counter by one.
    while (std::getline(file, line)) {

        // Convert the value from string to integrer
        value = stoi(line);

        // check if it's already in the list
        if (list.find(value) != list.end())
        {
            list[value] += 1;
        }
        else
        {
            list.insert({value, 1});
        }

    }

    // Convert the value into a vector
    std::vector<std::pair<int, int>> sortedList(list.begin(), list.end());

    // Sort the vector by the largest counted number.
    sort(sortedList.begin(), sortedList.end(),
             [](const auto& a, const auto& b) {
                 return a.second > b.second;
             });

    // Read the size of the list
    int sum = sortedList.size();

    // Multiply the three most reoccuring values
    int x = sortedList[0].first * sortedList[1].first * sortedList[2].first;

    // Multiply the three least reoccuring values
    int y = sortedList[sum - 1].first * sortedList[sum - 2].first * sortedList[sum - 3].first;

    // print the results
    std::print("Most occuring: {}\n", x);
    std::print("Least occuring: {}\n", y);

    return 0;
}
