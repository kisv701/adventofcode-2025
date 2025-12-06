#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> read_input_lines(const std::string &filename)
{
    std::vector<std::string> lines;
    std::ifstream file(filename);
    if (!file)
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return lines;
    }
    std::string line;
    while (std::getline(file, line))
    {
        lines.push_back(line);
    }
    return lines;
}

std::vector<std::string> sample_input()
{
    return {
        "L68",
        "L30",
        "R48",
        "L5",
        "R60",
        "L55",
        "L1",
        "L99",
        "R14",
        "L82",
        "L68",
    };
}

int main()
{
    int dial_position = 50;
    std::vector<std::string> input = read_input_lines("day1/input.txt");
    // std::vector<std::string> input = sample_input();

    int zeros = 0;
    int total_zero_crossings = 0;
    for (std::string const &line : input)
    {
        int sign = (line[0] == 'R') ? 1 : -1;
        int steps = std::stoi(line.substr(1));
        const int full_revolutions = steps / 100;
        int curren_zero_crossings = full_revolutions;
        int positive_steps = steps % 100;
        if (sign == -1)
        {
            positive_steps = 100 - (steps % 100);
        }
        if (positive_steps == 100)
        {
            curren_zero_crossings--;
        }
        const int previous_position = dial_position;
        dial_position += positive_steps;
        dial_position %= 100;
        if (dial_position == 0)
        {
            zeros++;
            curren_zero_crossings++;
        }

        if (sign == 1 && previous_position > dial_position && dial_position != 0 && previous_position != 0)
        {
            curren_zero_crossings++;
        }
        if (sign == -1 && previous_position < dial_position && dial_position != 0 && previous_position != 0)
        {
            curren_zero_crossings++;
        }
        total_zero_crossings += curren_zero_crossings;
    }
    std::cout << "Number of times dial position was zero: " << zeros << std::endl;
    std::cout << "Dial passed or landed on zero position " << total_zero_crossings << " times." << std::endl;
    return 0;
}