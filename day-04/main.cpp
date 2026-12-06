#include <fstream>
#include <iostream>
#include <print>

int instructions(std::string barcode)
{
    int n = barcode.size();
    for (int len = 1; len <= n; ++len)
    {
        bool valid = true;
        for (int offset = 0; offset < len && valid; ++offset)
        {
            char expected = '?';

            for (int j = offset; j < n; j += len)
            {
                char ch = barcode[j];
                if (ch == '?')
                {
                    continue;
                }
                if (expected == '?')
                {
                    expected = ch;
                }
                else if (expected != ch)
                {
                    valid = false;
                    break;
                }
            }
        }

        if (valid)
        {
            return len;
        }
    }

    return 0;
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

    int answerPart1 = 0;
    int answerPart2 = 0;
    std::string barcode;
    std::string barcodeLong;

    // Read the file line by line
    while (std::getline(file, barcode))
    {
        // Part 1: calculate the number of needed instructions.
        answerPart1 += instructions(barcode);
        // For part 2, we need to add every line into a single long string.
        for (char c : barcode)
        {
            if (!isspace(c))
            {
                barcodeLong += c;
            }
        }
    }

    // Part 2: calculate the number of needed instructions.
    answerPart2 += instructions(barcodeLong);

    // Print the total number of instructions
    std::print("Part 1: {}\n", answerPart1);
    std::print("Part 2: {}\n", answerPart2);

    return 0;
}
