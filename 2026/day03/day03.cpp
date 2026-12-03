#include <fstream>
#include <iostream>
#include <vector>
#include <string>

const std::string src = "day03.txt";

/*
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    };
*/

long part1(std::ifstream &file) {
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    }
    unsigned out = 0;
    for (int top = 0; top<lines.size()-1; top++) {
    for (int left = 0; left<lines[0].length() - 1; left++) {
        //std::cout << top << ", " << left << std::endl;
        if (lines[top][left] == '#') {
            for (int size = 1;
                left+size < lines[0].length() && top+size < lines.size(); 
                size++) {
                if (lines[top][left+size] == '#') {
                    //std::cout << top << ", " << left << " [" << size << "]" << std::endl;
                    if (lines[top+size][left] == '#' && lines[top+size][left+size] == '#') {
                        out++;
                        //std::cout << top << ", " << left << std::endl;
                    }
                }
            }
        }
    }
    }


    return out;
}

struct Pair {
    int x;
    int y;

    Pair CCW() const {
        return Pair{-y, x};
    }
    Pair CW() const {
        return Pair{y, -x};
    }
    bool operator<(const Pair& other) const {
        return (x < other.x && y < other.y);
    }
    bool operator>(const Pair& other) const {
        return (x > other.x && y > other.y);
    }
};

long part2(std::ifstream &file) {
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    }

    unsigned out = 0;
    for (int top = 0; top<lines.size()-1; top++) {
    for (int left = 0; left<lines[0].length() - 1; left++) {
        
    }
    }

    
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
