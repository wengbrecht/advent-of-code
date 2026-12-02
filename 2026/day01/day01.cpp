#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>

/*
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    }
*/


const std::string src = "day01.txt";

long string_to_int(const std::string& str) {
    long result = 0;
    for (char c : str) {
        if (c < '0' || c > '9') {
            throw std::invalid_argument("Invalid character in string: " + str);
        }
        result = result * 10 + (c - '0');
    }
    return result;
}

long part1(std::ifstream &file) {
    std::unordered_map<std::string, int> map;
    long out = 1;
    for (std::string line; std::getline(file, line);) {
        map[line]++;
    }


    for (int i = 0; i<3; i++){
        auto max_it = std::max_element(
            map.begin(), 
            map.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second;
            }
        );
        //std::cout << max_it->first << std::endl;
        out *= string_to_int(max_it->first);
        max_it->second = 0;
    }

    return out;
}

long part2(std::ifstream &file) {
    std::unordered_map<std::string, int> map;
    long out = 1;
    for (std::string line; std::getline(file, line);) {
        map[line]++;
    }


    for (int i = 0; i<3; i++){
        auto min_it = std::min_element(
            map.begin(), 
            map.end(),
            [](const auto& a, const auto& b) {
                return a.second < b.second; // Keep '<' here!
            }
        );
        //std::cout << max_it->first << std::endl;
        out *= string_to_int(min_it->first);
        map.erase(min_it->first);
    }

    return out;
}

int main() {
    std::ifstream file(src);
    if (!file) {
        std::cerr << "Could not open " << src << "\n";
        return 1;
    }

    std::cout << part1(file) << std::endl;
    file.clear();                 // clear the EOF flag
    file.seekg(0, std::ios::beg); // go back to the start of the file

    std::cout << part2(file) << std::endl;

    return 0;
}
