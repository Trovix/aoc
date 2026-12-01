#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(int argc, char* argv[]) {
    const std::string input_path = argc > 1 ? argv[1] : "input.txt";
    std::ifstream input(input_path);
    if (!input) {
        std::cerr << "Could not open " << input_path << '\n';
        return 1;
    }

    std::vector<std::string> lines;
    for (std::string line; std::getline(input, line);) {
        lines.push_back(line);
        //std::cout << line << '\n';

    }

    std::vector<int> occurences(1000, 0);

    for(std::string line : lines){
        int id = std::stoi(line);
        occurences[id]++;
    }
    
    std::vector<std::pair<int, int>> top(3, {0, -1});

    for (int i = 0; i < occurences.size(); ++i) {
        for (int j = 0; j < 3; ++j) {
        if (top[j].second == -1 || occurences[i] > top[j].first) {
            
            for (int k = 2; k > j; --k) {
                top[k] = top[k - 1];
            }

            top[j] = {occurences[i], i};
            break;
            }
        }
    }

    std::vector<std::pair<int, int>> bottom(3, {0, -1});

    for (int i = 0; i < occurences.size(); ++i) {
        if (occurences[i] == 0) continue; 

        for (int j = 0; j < 3; ++j) {
            if (bottom[j].second == -1 || occurences[i] < bottom[j].first) {
                for (int k = 2; k > j; --k) {
                    bottom[k] = bottom[k - 1];
                }

                bottom[j] = {occurences[i], i};
                break;
            }
        }
    }
    

    int high_multiple = top[0].second * top[1].second * top[2].second;
    int low_multiple = bottom[0].second * bottom[1].second * bottom[2].second;
    
    std::cout << "High ID multiplie: " << high_multiple << '\n';
    std::cout << "Low ID multiple: "   << low_multiple  << '\n';

    
    
    return 0;
}
