#include <algorithm>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

struct Point {
    std::int64_t x, y, z;
};

struct Connection {
    std::int64_t distance_squared;
    std::size_t first, second;
};

class Circuits {
public:
    explicit Circuits(std::size_t count)
        : parent_(count), size_(count, 1), count_(count) {
        std::iota(parent_.begin(), parent_.end(), 0);
    }

    std::size_t find(std::size_t box) {
        while (parent_[box] != box) {
            parent_[box] = parent_[parent_[box]];
            box = parent_[box];
        }
        return box;
    }

    bool connect(std::size_t first, std::size_t second) {
        first = find(first);
        second = find(second);
        if (first == second) {
            return false;
        }
        if (size_[first] < size_[second]) {
            std::swap(first, second);
        }
        parent_[second] = first;
        size_[first] += size_[second];
        --count_;
        return true;
    }

    std::size_t count() const { return count_; }

    std::int64_t largest_three_product() const {
        std::vector<std::size_t> sizes;
        for (std::size_t box = 0; box < parent_.size(); ++box) {
            if (parent_[box] == box) {
                sizes.push_back(size_[box]);
            }
        }
        if (sizes.size() < 3) {
            return 0;
        }
        std::sort(sizes.rbegin(), sizes.rend());
        return static_cast<std::int64_t>(sizes[0]) * sizes[1] * sizes[2];
    }

private:
    std::vector<std::size_t> parent_;
    std::vector<std::size_t> size_;
    std::size_t count_;
};

int main(int argc, char* argv[]) {
    try {
        if (argc > 3) {
            throw std::runtime_error("Usage: main [input.txt] [part-one connections]");
        }
        const std::string input_path = argc > 1 ? argv[1] : "input.txt";
        std::ifstream input(input_path);
        if (!input) {
            throw std::runtime_error("Could not open " + input_path);
        }

        std::size_t connection_limit = 1000;
        if (argc > 2) {
            const std::string argument = argv[2];
            if (argument.empty() || argument.find_first_not_of("0123456789") != std::string::npos) {
                throw std::runtime_error("The connection count must be a nonnegative integer.");
            }
            connection_limit = std::stoull(argument);
        }

        std::vector<Point> boxes;
        for (std::string line; std::getline(input, line);) {
            if (line.find_first_not_of(" \t\r") == std::string::npos) {
                continue;
            }
            std::istringstream coordinates(line);
            Point point{};
            char first_comma = 0, second_comma = 0;
            if (!(coordinates >> point.x >> first_comma >> point.y >> second_comma >> point.z)
                || first_comma != ',' || second_comma != ',') {
                throw std::runtime_error("Invalid junction-box coordinates: " + line);
            }
            coordinates >> std::ws;
            if (!coordinates.eof()) {
                throw std::runtime_error("Unexpected text after junction-box coordinates.");
            }
            boxes.push_back(point);
        }
        if (boxes.size() < 3) {
            throw std::runtime_error("At least three junction boxes are required.");
        }

        std::vector<Connection> connections;
        connections.reserve(boxes.size() * (boxes.size() - 1) / 2);
        for (std::size_t first = 0; first < boxes.size(); ++first) {
            for (std::size_t second = first + 1; second < boxes.size(); ++second) {
                const auto dx = boxes[first].x - boxes[second].x;
                const auto dy = boxes[first].y - boxes[second].y;
                const auto dz = boxes[first].z - boxes[second].z;
                connections.push_back({dx * dx + dy * dy + dz * dz, first, second});
            }
        }
        // Squared distances preserve the ordering without floating-point rounding.
        std::sort(connections.begin(), connections.end(), [](const auto& left, const auto& right) {
            if (left.distance_squared != right.distance_squared) {
                return left.distance_squared < right.distance_squared;
            }
            if (left.first != right.first) {
                return left.first < right.first;
            }
            return left.second < right.second;
        });
        if (connection_limit > connections.size()) {
            throw std::runtime_error("Too few box pairs; use 10 connections for the example.");
        }

        Circuits first_part(boxes.size());
        for (std::size_t index = 0; index < connection_limit; ++index) {
            // Every pair counts, including pairs already in the same circuit.
            first_part.connect(connections[index].first, connections[index].second);
        }

        Circuits second_part(boxes.size());
        std::int64_t last_x_product = 0;
        for (const auto& connection : connections) {
            if (second_part.connect(connection.first, connection.second)
                && second_part.count() == 1) {
                last_x_product = boxes[connection.first].x * boxes[connection.second].x;
                break;
            }
        }

        std::cout << first_part.largest_three_product() << '\n'
                  << last_x_product << '\n';
        return 0;
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
