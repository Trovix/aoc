#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <vector>

namespace part1 {

//Tr0vix AoC 2025 day 4

//lowkey this code is inefficient asf

bool check_for_roll(int x, int y, std::vector<std::vector<char>>& grid){


    if((x < 0 || x >= grid.size()) || (y < 0 || y >= grid.size())){                 //bounds check
        return false;
    }

    std::vector<char> line = grid[y];
    char cell = line[x];

    if(cell == '@'){
        return true;
    }
    else{
        return false;
    }

}

int rolls = 0;
void solve(std::istream& file){


    std::string line;
    std::vector<std::vector<char>> grid;
    std::vector<std::vector<char>> last_grid;
    std::vector<std::vector<int>> marked_positions;


    //----------------------------------------------------------
    while (std::getline(file, line)) {                                              //go thru input line by line

        std::vector<char> line_vct_placeholder;

        for(int i = 0; i<line.length(); i++){                                       //makes it into one big vector
            line_vct_placeholder.push_back(line[i]);
        }

        grid.push_back(line_vct_placeholder);


    }
    //-------------------------------------------------------------




        for(int j = 0; j < grid.size(); j++){
            std::vector<char>& row = grid[j];

            for(int i = 0; i < row.size(); i++){

                if(row[i] == '@'){


                    int sum = check_for_roll(i - 1, j - 1, grid) +          //top left
                            check_for_roll(i, j - 1, grid) +              //top mid
                            check_for_roll(i + 1, j - 1, grid) +          //top right
                            check_for_roll(i - 1, j, grid) +              //mid left
                            check_for_roll(i + 1, j, grid) +              //mid right
                            check_for_roll(i - 1, j + 1, grid) +          //bottom left
                            check_for_roll(i, j + 1, grid) +              //bottom mid
                            check_for_roll(i + 1, j + 1, grid);           //bottom right

                    if(sum<4){
                        rolls = rolls + 1;

                    }

                }
            }
        }

    //then we update grid





std::cout << rolls;


}

} // namespace part1

namespace part2 {

//Tr0vix AoC 2025 day 4

bool check_for_roll(int x, int y, std::vector<std::vector<char>>& grid){


    if((x < 0 || x >= grid.size()) || (y < 0 || y >= grid.size())){                 //bounds check
        return false;
    }

    std::vector<char> line = grid[y];
    char cell = line[x];

    if(cell == '@'){
        return true;
    }
    else{
        return false;
    }

}

int rolls = 0;
void solve(std::istream& file){


    std::string line;
    std::vector<std::vector<char>> grid;
    std::vector<std::vector<char>> last_grid;
    std::vector<std::vector<int>> marked_positions;


    //----------------------------------------------------------
    while (std::getline(file, line)) {                                              //go thru input line by line

        std::vector<char> line_vct_placeholder;

        for(int i = 0; i<line.length(); i++){                                       //makes it into one big vector
            line_vct_placeholder.push_back(line[i]);
        }

        grid.push_back(line_vct_placeholder);


    }
    //-------------------------------------------------------------

    while(grid != last_grid){
      last_grid = grid;
      marked_positions.clear();
      //first we cycle through all the cells and mark cells that we change
        for(int j = 0; j < grid.size(); j++){
            std::vector<char>& row = grid[j];

            for(int i = 0; i < row.size(); i++){

                if(row[i] == '@'){


                    int sum = check_for_roll(i - 1, j - 1, grid) +          //top left
                            check_for_roll(i, j - 1, grid) +              //top mid
                            check_for_roll(i + 1, j - 1, grid) +          //top right
                            check_for_roll(i - 1, j, grid) +              //mid left
                            check_for_roll(i + 1, j, grid) +              //mid right
                            check_for_roll(i - 1, j + 1, grid) +          //bottom left
                            check_for_roll(i, j + 1, grid) +              //bottom mid
                            check_for_roll(i + 1, j + 1, grid);           //bottom right

                    if(sum<4){
                        rolls = rolls + 1;
                        std::vector<int> marked_cell = {i, j};
                        marked_positions.push_back(marked_cell);
                    }

                }
            }
        }

    //then we update grid

    for(int i = 0;  i < marked_positions.size(); i++){
        std::vector<int> cell_to_change = marked_positions[i];
        int x = cell_to_change[0];
        int y = cell_to_change[1];
        grid[y][x] = '.';

    }


}
std::cout << rolls;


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
