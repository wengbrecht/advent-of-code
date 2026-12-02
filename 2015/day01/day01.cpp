#include <fstream>
#include <iostream>
#include <string>

const std::string src = "day01.txt";

/*
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    }
*/

long part1(std::ifstream &file) {
    std::string line;
    std::getline(file, line);
    int level = 0;
    for (char c : line) {
        level -= (int)c *2 -81;
    }
    return level;
}

long part2(std::ifstream &file) {
    std::string line;
    std::getline(file, line);
    int level = 0;
    char* ptr = &(line[0]);
    while (level >= 0 && *ptr != '\0') {
        level -= (int)(*ptr)*2 -81;
        ptr++;
    }
    return ptr - &(line[0]);
}

int main() {
    std::ifstream file(src);
    if (!file) {
        std::cerr << "Could not open " << src << "\n";
        return 1;
    }

    std::cout << part1(file) << std::endl;
    file.clear();
    file.seekg(0, std::ios::beg);
    std::cout << part2(file) << std::endl;

    return 0;
}
