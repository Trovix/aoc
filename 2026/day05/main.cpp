#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <format>
#include <algorithm>
#include <unordered_set>

std::vector<std::string> split_buttons(const std::string& line) {
    std::vector<std::string> buttons;
    std::size_t pos = 0;
    while ((pos = line.find('[', pos)) != std::string::npos) {
        auto end = line.find(']', pos + 1);
        if (end == std::string::npos) break;

        buttons.push_back(line.substr(pos + 1, end - pos - 1));
        pos = end + 1;
    }
    return buttons;
}

void apply_button(const std::string& button, int& value){
    int result = value;
    if(button.length() == 1){
        result = (value * 10) + std::stoi(button);
    }
    else if(button[0] == '*'){
        result = value * std::stoi(button.substr(1));
    }
    else if(button[0] == '/'){
        result = value / std::stoi(button.substr(1));
    }
    else if(button == "bksp"){
        result = value/10;
    }
    else if(button == "oct"){
        result = std::stoi(std::format("{:o}", value)); //chat is this niche

    }
    else{
        std::string digits = std::to_string(value);
        std::replace(digits.begin(), digits.end(), button.front(), button.back());
        result = std::stoi(digits);
    }

    if(result <= 9999){
        value = result;
    }
    return;

}

int main(int argc, char* argv[]) {
    const std::string input_path = argc > 1 ? argv[1] : "input.txt";
    std::ifstream input(input_path);
    if (!input) {
        std::cerr << "Could not open " << input_path << '\n';
        return 1;
    }

    std::string line;
    if (!std::getline(input, line)) {
        std::cerr << "Could not read the input line.\n";
        return 1;
    }

    std::vector<std::string> buttons = split_buttons(line);
    long long total_sum = 0;
    std::unordered_set<int> seen{0};

    for(int i = 0; i < buttons.size(); i++){
        for(int j = 0; j < buttons.size(); j++){
            for(int k = 0; k< buttons.size(); k++){
                int result = 0;
                apply_button(buttons[i], result);
                seen.insert(result);
                apply_button(buttons[j], result);
                seen.insert(result);
                apply_button(buttons[k], result);
                seen.insert(result);

            }
        }
    }

    std::size_t previous_size;

    do {
        previous_size = seen.size();
        std::vector<int> values(seen.begin(), seen.end());

        for (int value : values) {
            for (const auto& button : buttons) {
                int next = value;
                apply_button(button, next);
                seen.insert(next);
            }
        }
    } while (seen.size() != previous_size);


    for (int value : seen) {
        total_sum += value;
    }

    std::cout << "Total = " << total_sum;


    return 0;
}
