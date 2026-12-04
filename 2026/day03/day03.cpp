#include <fstream>
#include <iostream>
#include <vector>
#include <unordered_set>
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
        //std::cout << line << std::endl;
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
    Pair operator-(const Pair& other) const {
        return {x - other.x, y - other.y};
    }
    Pair operator+(const Pair& other) const {
        return {x + other.x, y + other.y};
    }
    bool operator<(const Pair& other) const { //other is in Q4 relative to self
        return (x < other.x && y < other.y);
    }
    bool operator>(const Pair& other) const { //other is in Q2 relative to self
        return (x > other.x && y > other.y);
    }
    bool operator>=(const Pair& other) const { //other is in Q2 relative to self
        return (x >= other.x && y >= other.y);
    }
    bool operator==(const Pair& other) const {
        return x == other.x && y == other.y;
    }
};
namespace std {
    template <>
    struct hash<Pair> {
        std::size_t operator()(const Pair& p) const noexcept {
            std::size_t h1 = std::hash<int>{}(p.x);
            std::size_t h2 = std::hash<int>{}(p.y);

            return h1 ^ (h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2));
        }
    };
}


long part2(std::ifstream &file) {
    std::unordered_set<Pair> Trees;
    int y = 0;
    for (std::string line; std::getline(file, line);) {
        //std::cout << line << std::endl;
        char* ptr = & line[0];

        while (*ptr != '\0') {
            if (*ptr == '#') Trees.insert({(int)(ptr - & line[0]), y});
            ptr++;
        }
        y++;
    }
    unsigned out = 0;

    for (Pair first : Trees) { //Topmost tree, topleft if not angled
        for (Pair second : Trees) { //Rightmost, topright if flat
            if (first == second) continue; //same tree
            if (first.x < second.x 
            && first.y >= second.y) { //Q4, inclusive of X, not Y axis
                Pair dir = second - first;
                if (Trees.count(first + dir.CW()) && Trees.count(second + dir.CW()))
                    out++;
            }
        }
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
    file.clear();
    file.seekg(0, std::ios::beg);
    std::cout << part2(file) << std::endl;

    return 0;
}


// magic constant for hashing
// struct operator overloading