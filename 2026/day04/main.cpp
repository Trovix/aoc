#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <algorithm>


int main(int argc, char* argv[]) {
    const std::string input_path = argc > 1 ? argv[1] : "input.txt";
    std::ifstream input(input_path);
    if (!input) {
        std::cerr << "Could not open " << input_path << '\n';
        return 1;
    }

    // size_t max_line_size = 0;

    std::vector<std::string> lines;
    for (std::string line; std::getline(input, line);) {
        lines.push_back(line);
        // max_line_size = std::max(max_line_size, line.length());
    }

    int total = 0;

    std::string merged;

    for (const std::string& line : lines) {
        merged += line;
    }

    lines.assign(1, merged); 


    for(std::string line : lines){
        int line_length = line.length();
        
        for(int pattern_length = 1; pattern_length <= line.length(); pattern_length++){
            std::string substring = line.substr(0, pattern_length);
            int curr_char = 0;
            while (curr_char < line_length) {

                char colour = line[curr_char];
                char& slot = substring[curr_char % pattern_length];

                if (colour != '?') {
                    if (slot == '?') {
                        slot = colour;
                    } else if (slot != colour) {
                        break;
                    }
                }

                ++curr_char;
            }

            if (curr_char == line_length) {
                total+=pattern_length;
                break;
            }

        }

    }

    std::cout << "total instructions: " << total;



    
    // std::cout << "Loaded " << lines.size() << " input lines.\n";
    // std::cout << "Max Length: " << max_line_size;
    return 0;
}
