#include <fstream>
#include <iostream>
#include <string>
#include <utility>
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
    }

    std::vector<std::pair<int, int>> trees;
    for (int y = 0; y < static_cast<int>(lines.size()); ++y) {
        for (int x = 0; x < static_cast<int>(lines[y].size()); ++x) {
            if (lines[y][x] == '#') {
                trees.emplace_back(x, y);
            }
        }
    }

    long long num_squares = 0;

    const auto has_tree = [&](int x, int y) {
        return y >= 0 && y < static_cast<int>(lines.size()) &&
               x >= 0 && x < static_cast<int>(lines[y].size()) &&
               lines[y][x] == '#';
    };

    for (const auto& a : trees) {
        for (const auto& b : trees) {
            if (a == b) {
                continue;
            }

            int dx = b.first - a.first;
            int dy = b.second - a.second;

            int cx = b.first - dy;
            int cy = b.second + dx;
            int dx_corner = a.first - dy;
            int dy_corner = a.second + dx;

            if (has_tree(cx, cy) && has_tree(dx_corner, dy_corner)) {
                num_squares++;
            }
        }
    }

    std::cout << num_squares / 4 << '\n';

    return 0;
}
