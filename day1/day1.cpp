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

int main()
{
    int dial_position = 50;
    std::vector<std::string> input = read_input_lines("day1/input.txt");

    int zeros = 0;
    for (std::string const &line : input)
    {
        int sign = (line[0] == 'R') ? 1 : -1;
        int steps = std::stoi(line.substr(1));
        dial_position += sign * steps;
        dial_position %= 100;
        if (dial_position < 0)
        {
            dial_position += 100;
        }
        if (dial_position == 0)
        {
            zeros++;
        }
    }
    std::cout << "Number of times dial position was zero: " << zeros << std::endl;
    return 0;
}