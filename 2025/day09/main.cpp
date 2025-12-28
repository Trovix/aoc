//difficulty ramped up like crazy w this one 

#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

using Integer = long long;

struct Point {
    Integer x;
    Integer y;
};

void sort_unique(std::vector<Integer>& values) {
    std::sort(values.begin(), values.end());
    values.erase(std::unique(values.begin(), values.end()), values.end());
}

int index_of(const std::vector<Integer>& values, Integer value) {
    return static_cast<int>(
        std::lower_bound(values.begin(), values.end(), value) - values.begin()
    );
}

Integer solve(const std::vector<Point>& points) {
    if (points.size() < 2) {
        return 0;
    }

    
    std::vector<Integer> xs;
    std::vector<Integer> ys;

    for (const auto& p : points) {
        xs.push_back(p.x);
        xs.push_back(p.x + 1);
        ys.push_back(p.y);
        ys.push_back(p.y + 1);
    }

    sort_unique(xs);
    sort_unique(ys);

    const int columns = static_cast<int>(xs.size()) - 1;
    const int rows = static_cast<int>(ys.size()) - 1;

    std::vector<std::vector<unsigned char>> allowed(
        rows, std::vector<unsigned char>(columns, 0)
    );

    
    for (std::size_t i = 0; i < points.size(); ++i) {
        const auto& a = points[i];
        const auto& b = points[(i + 1) % points.size()];

        if (a.x != b.x && a.y != b.y) {
            throw std::runtime_error(
                "Consecutive points must share x or y"
            );
        }

        int left = index_of(xs, std::min(a.x, b.x));
        int right = index_of(xs, std::max(a.x, b.x));
        int top = index_of(ys, std::min(a.y, b.y));
        int bottom = index_of(ys, std::max(a.y, b.y));

        for (int y = top; y <= bottom; ++y) {
            for (int x = left; x <= right; ++x) {
                allowed[y][x] = 1;
            }
        }
    }

    
    for (int y = 0; y < rows; ++y) {
        std::vector<Integer> crossings;

        for (std::size_t i = 0; i < points.size(); ++i) {
            const auto& a = points[i];
            const auto& b = points[(i + 1) % points.size()];

            if (a.x == b.x &&
                std::min(a.y, b.y) <= ys[y] &&
                ys[y] < std::max(a.y, b.y)) {
                crossings.push_back(a.x);
            }
        }

        std::sort(crossings.begin(), crossings.end());

        for (std::size_t k = 0; k + 1 < crossings.size(); k += 2) {
            int left = index_of(xs, crossings[k]);
            int right = index_of(xs, crossings[k + 1]);

            std::fill(
                allowed[y].begin() + left,
                allowed[y].begin() + right + 1,
                1
            );
        }
    }


    std::vector<std::vector<int>> outside(
        rows + 1, std::vector<int>(columns + 1, 0)
    );

    for (int y = 0; y < rows; ++y) {
        for (int x = 0; x < columns; ++x) {
            outside[y + 1][x + 1] =
                (allowed[y][x] ? 0 : 1)
                + outside[y][x + 1]
                + outside[y + 1][x]
                - outside[y][x];
        }
    }

    Integer best = 0;

    for (std::size_t i = 0; i < points.size(); ++i) {
        for (std::size_t j = i + 1; j < points.size(); ++j) {
            Integer min_x = std::min(points[i].x, points[j].x);
            Integer max_x = std::max(points[i].x, points[j].x);
            Integer min_y = std::min(points[i].y, points[j].y);
            Integer max_y = std::max(points[i].y, points[j].y);

            Integer area =
                (max_x - min_x + 1) * (max_y - min_y + 1);

            if (area <= best) {
                continue;
            }

            int left = index_of(xs, min_x);
            int right = index_of(xs, max_x) + 1;
            int top = index_of(ys, min_y);
            int bottom = index_of(ys, max_y) + 1;

            int outside_blocks =
                outside[bottom][right]
                - outside[top][right]
                - outside[bottom][left]
                + outside[top][left];

            if (outside_blocks == 0) {
                best = area;
            }
        }
    }

    return best;
}

int main(int argc, char* argv[]) {
    const std::string input_path = argc > 1 ? argv[1] : "input.txt";
    std::ifstream input(input_path);

    if (!input) {
        std::cerr << "Could not open " << input_path << '\n';
        return 1;
    }

    try {
        std::vector<Point> points;

        for (std::string line; std::getline(input, line);) {
            if (line.empty() || line == "\r") {
                continue;
            }

            auto comma = line.find(',');

            if (comma == std::string::npos) {
                throw std::runtime_error(
                    "Expected a coordinate in x,y format"
                );
            }

            points.push_back({
                std::stoll(line.substr(0, comma)),
                std::stoll(line.substr(comma + 1))
            });
        }

        std::cout << solve(points) << '\n';
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}