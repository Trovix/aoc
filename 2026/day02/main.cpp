#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int moved = 0;

enum struct Position {
        R,
        O,
        Y,
        G,
        B,
        V
    };

Position position_from_char(char in){
    switch (in){
        case 'r':
            return Position::R;
        case 'o':
            return Position::O;
        case 'y':
            return Position::Y;
        case 'g':
            return Position::G;
        case 'b': 
            return Position::B;
        case 'v': 
            return Position::V;
    }
}

void iterate_position(Position &position){
    if(position == Position::V){
        position = Position::R;
    }
    else{
        position = static_cast<Position>(static_cast<int>(position) + 1);
    }
}

void move_position(char c, Position &position){
    Position target = position_from_char(c);
    if(target == position){
        moved += 6;
        return;
    }

    while(target != position){
        iterate_position(position);
        moved++;
    }
    return;
    
}

int longest_route(std::string &string) {
    int moved = 0;
    std::vector<int> instructions(6, 0);

    for (char c : string) {
        instructions[static_cast<int>(position_from_char(c))]++;
    }

    int current = 0; 
    int order[] = {0, 5, 4, 3, 2, 1}; // R V B G Y O

    for (int target : order) {
        int count = instructions[target];

        if (count == 0) {
            continue; 
        }

        int distance = target - current;
        if (distance <= 0) {
            distance += 6;
        }

        moved += distance;        
        moved += (count - 1) * 6; 
        current = target;
    }

    return moved;
}

int main(int argc, char* argv[]) {
    const std::string input_path = argc > 1 ? argv[1] : "input.txt";
    std::ifstream input(input_path);

    std::string line;
    std::getline(input, line);
        
    int second_sol = longest_route(line);

    Position current_position = Position::R;
    
    
    for(char c : line){
        move_position(c, current_position);
    }
    std::cout << moved << '\n' << second_sol;

    return 0;
}