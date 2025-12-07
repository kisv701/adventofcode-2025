#include <iostream>
#include <fstream>
#include <string>
#include <vector>

struct ProductIdRange
{
    std::uint64_t start;
    std::uint64_t end;
    ProductIdRange(std::string const &range_str)
    {
        size_t dash_pos = range_str.find('-');
        start = std::stoull(range_str.substr(0, dash_pos));
        end = std::stoull(range_str.substr(dash_pos + 1));
    }
};

std::vector<ProductIdRange> read_input_lines(const std::string &filename)
{
    std::vector<std::string> lines;
    std::ifstream file(filename);
    if (!file)
    {
        std::cerr << "Error opening file: " << filename << std::endl;
        return std::vector<ProductIdRange>{};
    }
    std::string raw_input;
    std::vector<ProductIdRange> out;
    std::size_t current_char_to_read = 0;
    std::getline(file, raw_input);
    while (current_char_to_read < raw_input.size())
    {
        std::size_t next_comma = raw_input.find(',', current_char_to_read);
        if (next_comma == std::string::npos)
        {
            next_comma = raw_input.size();
        }
        std::string part = raw_input.substr(current_char_to_read, next_comma - current_char_to_read);

        out.push_back(ProductIdRange(part));
        current_char_to_read = next_comma + 1;
    }

    return out;
}

std::vector<ProductIdRange> sample_input()
{
    return {
        ProductIdRange("11-22"),
        ProductIdRange("95-115"),
        ProductIdRange("998-1012"),
        ProductIdRange("1188511880-1188511890"),
        ProductIdRange("222220-222224"),
        ProductIdRange("1698522-1698528"),
        ProductIdRange("446443-446449"),
        ProductIdRange("38593856-38593862"),
        ProductIdRange("565653-565659"),
        ProductIdRange("824824821-824824827"),
        ProductIdRange("2121212118-2121212124")};
};

void part1(std::vector<ProductIdRange> const &input)
{
    std::uint64_t sum_bad_ids = 0;
    for (ProductIdRange const &range : input)
    {
        for (std::uint64_t id = range.start; id <= range.end; ++id)
        {
            std::string id_str = std::to_string(id);
            if (id_str.size() % 2 != 0)
            {
                continue;
            }
            std::string first_half = id_str.substr(0, id_str.size() / 2);
            std::string second_half = id_str.substr(id_str.size() / 2);
            if (first_half == second_half)
            {
                sum_bad_ids += id;
            }
        }
    }
    std::cout << "Sum of bad IDs: " << sum_bad_ids << std::endl;
}

int main()
{
    std::vector<ProductIdRange> input = read_input_lines("day2/input.txt");
    // std::vector<ProductIdRange> input = sample_input();
    part1(input);
    return 0;
}