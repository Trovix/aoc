#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

namespace part1 {

// Tr0vix AoC 2025 day 3 part 1

long long total_joltage = 0;


std::vector<int> find_value(int start_pos, int finish_pos, std::string bank){
    int scan = 9;
    bool done = false;
    int high = 0;
    int high_pos = 0;
    while(done == false){
        for(int pos = start_pos; pos <= finish_pos; pos++){
            char c = bank[pos];
            int i = c - '0';
            if (i == scan){
                high = i;
                high_pos = pos;
                done = true;
                break;
            }
        }
        scan--;
    }
    return {high, high_pos};
}

void solve(std::istream& file) {

    std::string bank;

    while (std::getline(file, bank)) {                                              //loop thru all battery banks
    int joltage_position = -1;
    int joltage = 0;
    long long bank_joltage = 0;
        for(int i = 0; i < 12; i++){
            std::vector<int> v = find_value(joltage_position + 1, bank.length() - 12 + i, bank);
            joltage = v[0];
            joltage_position = v[1];
            bank_joltage = bank_joltage * 10 + joltage;
        }

        total_joltage = total_joltage + bank_joltage;
    }

    std::cout << total_joltage;

    return;
}

} // namespace part1

namespace part2 {

// Tr0vix AoC 2025 day 3 part 2

long long total_joltage = 0;


std::vector<int> find_value(int start_pos, int finish_pos, std::string bank){
    int scan = 9;
    bool done = false;
    int high = 0;
    int high_pos = 0;
    while(done == false){
        for(int pos = start_pos; pos <= finish_pos; pos++){
            char c = bank[pos];
            int i = c - '0';
            if (i == scan){
                high = i;
                high_pos = pos;
                done = true;
                break;
            }
        }
        scan--;
    }
    return {high, high_pos};
}

void solve(std::istream& file) {

    std::string bank;

    while (std::getline(file, bank)) {                                              //loop thru all battery banks
    int joltage_position = -1;
    int joltage = 0;
    long long bank_joltage = 0;
        for(int i = 0; i < 12; i++){
            std::vector<int> v = find_value(joltage_position + 1, bank.length() - 12 + i, bank);
            joltage = v[0];
            joltage_position = v[1];
            bank_joltage = bank_joltage * 10 + joltage;
        }

        total_joltage = total_joltage + bank_joltage;
    }

    std::cout << total_joltage;

    return;
}

} // namespace part2

int main(int argc, char* argv[]) {
    const std::string input_path = argc > 1 ? argv[1] : "input.txt";
    std::ifstream input(input_path);
    if (!input) {
        std::cerr << "Could not open " << input_path << '\n';
        return 1;
    }

    const std::string input_text{
        std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()
    };
    std::istringstream first_input(input_text);
    std::istringstream second_input(input_text);

    part1::solve(first_input);
    std::cout << '\n';
    part2::solve(second_input);
    std::cout << '\n';
    return 0;
}
