#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>

namespace part1 {

//Tr0vix AoC 2025 day 1

int position = 50;                                  //original position
int password = 0;

void solve(std::istream& file){

    std::string line;
    while (std::getline(file, line)) {              //go thru input line by line
    char letter = line[0];                          //select first character (represents direction)
    int number = std::stoi(line.substr(1));         //remaining characters are the number of rotations

    if (letter == 'R'){
        position = position + number;
    }

    if(letter == 'L'){
        position = position - number;
    }

    position = position % 100;                      //wrap so remains between 0-99


    if(position == 0){
        password++;                                 //count number of zeros
    }

    }

    std::cout << password;                          //print output
    return;

}

} // namespace part1

namespace part2 {

//Tr0vix AoC 2025 day 1 part 2

int position = 50;                                  //original position
int password = 0;

void solve(std::istream& file){


    std::string line;

    while (std::getline(file, line)) {              //go thru input line by line
        char letter = line[0];                          //select first character (represents direction)
        int number = std::stoi(line.substr(1));         //remaining characters are the number of rotations

        while (letter == 'R' && number > 0){
        position++;
        number--;
        if (position == 100){
            position = 0;
            password++;
        }
        }


        while(letter == 'L' && number > 0){
        position--;
        number--;
        if (position == 0){
            password++;
        }
        if (position == -1){
            position = 99;
        }
        }

    }



    std::cout << password;                          //print output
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
