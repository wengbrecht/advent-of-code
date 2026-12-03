#include <fstream>
#include <iostream>
#include <vector>
#include <string>

const std::string src = "day02_example.txt";

/*
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    }
*/


long string_to_int(char* ptr, int len) {
    long result = 0;
    for (int i = 0; i<len; i++) {
        result = result * 10 + (ptr[i] - '0');
    }
    return result;
}


long part1(std::ifstream &file) {
    for (std::string line; std::getline(file, line);) {
        std::cout << line << std::endl;

        int size[3];
        unsigned long out;
        char* start = & line[0];
        char* end = & line[0];

        for (int i = 0; i<3; i++) {
            while (*end != '\0' && *end != 'x')  end++;
            size[i] = string_to_int(start, end-start);
            start = end+1;
            end ++;
            //std::cout << size[i] << std::endl;
        }
    }

    return 0;
}

long part2(std::ifstream &file) {
    return 0;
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
