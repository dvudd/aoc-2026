#include <fstream>
#include <iostream>
#include <print>
#include <vector>
#include <algorithm>
#include <string>
#include <set>

int next_instruction(int current, std::string instruction, bool part_two)
{
    int new_current = 0;
    if (instruction.size() == 1)
    {
        if (current == 0)
        {
            new_current = std::stoi(instruction);
        }
        else
        {
            std::string current_string = std::to_string(current);
            current_string += instruction;
            new_current = std::stoi(current_string);
        }
    }
    else if (instruction.find("*") != std::string::npos)
    {
        std::string nr = instruction;
        nr.erase(std::remove(nr.begin(), nr.end(), '*'), nr.end());

        int multiply = std::stoi(nr);
        new_current = current * multiply;
    }
    else if (instruction.find("/") != std::string::npos)
    {
        std::string nr = instruction;
        nr.erase(std::remove(nr.begin(), nr.end(), '/'), nr.end());

        int divide = std::stoi(nr);
        new_current = current / divide;
    }
    else if (instruction.find("->") != std::string::npos)
    {
        size_t arrow = instruction.find("->");

        std::string from = instruction.substr(0, arrow);
        std::string to = instruction.substr(arrow + 2);

        // Remove whitespace
        from.erase(0, from.find_first_not_of(" \t"));
        from.erase(from.find_last_not_of(" \t") + 1);

        to.erase(0, to.find_first_not_of(" \t"));
        to.erase(to.find_last_not_of(" \t") + 1);

        std::string current_string = std::to_string(current);

        size_t position = 0;

        while ((position = current_string.find(from, position)) != std::string::npos)
        {
            current_string.replace(position, from.length(), to);
            position += to.length();
        }

        new_current = std::stoi(current_string);
    }
    else if (instruction == "oct")
    {
        std::string octal;
        int number = current;

        if (number == 0)
        {
            octal = "0";
        }
        else
        {
            while (number > 0)
            {
                octal = std::to_string(number % 8) + octal;
                number /= 8;
            }
        }

        new_current = std::stoi(octal);
    }
    else // bksp
    {
        new_current = current / 10;
    }

    if (part_two && new_current > 9999)
    {
        return current;
    }

    return new_current;
}


int part_one(std::vector<std::string>& input)
{
    std::set<int> number_seen;
    number_seen.insert(0);

    // Press 1
    for (std::string& instruction : input)
    {
        int current_push1 = next_instruction(0, instruction, false);
        number_seen.insert(current_push1);

        // Press 2
        for (std::string& instruction : input)
        {
            int current_push2 = next_instruction(current_push1, instruction, false);
            number_seen.insert(current_push2);

            // Press 3
            for (std::string& instruction : input)
            {
                int current_push3 = next_instruction(current_push2, instruction, false);
                number_seen.insert(current_push3);
            }
        }
    }
    int sum_keys = 0;
    for (int number : number_seen)
    {
        sum_keys += number;
    }

    return sum_keys;
}

int part_two(std::vector<std::string> input)
{
    std::set<int> number_seen;
    number_seen.insert(0);
    std::set<int> current_possible;
    current_possible.insert(0);

    while (!current_possible.empty())
    {
        std::set<int> next;
        for (int i : current_possible)
            {
                for (std::string& instruction : input)
                {
                    int current_push = next_instruction(i, instruction, true);
                    if (number_seen.insert(current_push).second)
                    {
                        next.insert(current_push);
                    }
            }
        }
        current_possible = next;
    }
    int sum_keys = 0;
    for (int nr : number_seen)
    {
        sum_keys += nr;
    }
    return sum_keys;
}


int main()
{
    // Open the file
    std::ifstream file("input.txt");

    // Throw an error is the file can't be opened.
    if (!file.is_open()) {
        std::cerr << "Error: could not open input.txt\n";
        return 1;
    }

    std::string input;
    std::vector<std::string> buttons;
    std::vector<std::string> part1;

    // Read the file line by line, remove whitespaces
    while (std::getline(file, input, ' '))
    {
        // Remove brackets
        char chars[] = "[]";
        for (int i = 0; i < strlen(chars); i++)
        {
            input.erase (std::remove(input.begin(), input.end(), chars[i]), input.end());
        }

        buttons.push_back(input);
    }

    //Input of [9] [*9] [/2] [1->9] [oct] [bksp] should result in: 4268

    int result_one = part_one(buttons);
    int result_two = part_two(buttons);
    std::print("Part 1: {}\n", result_one);
    std::print("Part 2: {}\n", result_two);

    return 0;
}
