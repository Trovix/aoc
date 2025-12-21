#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>

namespace part1 {

//Tr0vix AoC 2025 day 1

 long long invalid_total = 0;

void solve(std::istream& file){

    std::string line;
    while (std::getline(file, line)) {              //get data
        std::stringstream commaStream(line);
        std::string commaPart;

        while (std::getline(commaStream, commaPart, ',')) { //split by commas

            std::stringstream dashStream(commaPart);
            std::string leftStr;
            std::string rightStr;

            std::getline(dashStream, leftStr, '-'); //split by dash
            std::getline(dashStream, rightStr, '-');

            long long left  = std::stoll(leftStr); //convert both numbers to ints
            long long right = std::stoll(rightStr);

            while (left <= right){ //run through all ids
                std::string id = std::to_string(left);
                if(id.size() % 2 == 0){
                    if((id.substr(0, id.size()/2)) == id.substr(id.size()/2)){ //split string "id" in half, check if halfs are equal
                        invalid_total = invalid_total + left; //if equal add the int to the total
                    }
                }
                left++; //increment until all Ids have been checked
            }
        }

    std::cout << invalid_total;

    }
return;
}

} // namespace part1

namespace part2 {

// Tr0vix AoC 2025 day 2 part 2

long long invalid_total = 0;

void solve(std::istream& file) {

    std::string line;

    while (std::getline(file, line)) {
        std::stringstream commaStream(line);
        std::string commaPart;

        while (std::getline(commaStream, commaPart, ',')) {

            std::stringstream dashStream(commaPart);
            std::string leftStr, rightStr;

            std::getline(dashStream, leftStr, '-');
            std::getline(dashStream, rightStr, '-');

            long long left  = std::stoll(leftStr);
            long long right = std::stoll(rightStr);

            while (left <= right) {
                std::string id = std::to_string(left);
                std::size_t len = id.size();

                for (int n = len; n >= 2; n--) {
                    if (len % n != 0) continue;

                    std::size_t chunk = len / n;
                    bool valid = true;

                    for (int i = 1; i < n; i++) {
                        if (id.substr(0, chunk) !=
                            id.substr(i * chunk, chunk)) {
                            valid = false;
                            break;
                        }
                    }

                    if (valid) {
                        invalid_total += left;
                        break;
                    }
                }

                left++;
            }
        }
    }

    std::cout << invalid_total;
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
