#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <unordered_set>

const std::string src = "day02.txt";
const std::string PATTERN = "roygbv";

auto mod_1based = [](auto a, auto n) {
    auto r = a % n;
    return r <= 0 ? r + n : r;
};

long part1(std::ifstream &file) {
    std::unordered_map<char, int> map;
    for (char c : PATTERN) map[c] = map.size();
    std::string line; std::getline(file, line);

    int out = mod_1based(map[line[0]], map.size());

    for (char* ptr = &(line[1]) ;*ptr != '\0'; ptr++){
        out += mod_1based(map[*ptr] - map[*(ptr-1)], (int)map.size());
    }

    return out;
}

long part2(std::ifstream &file) {
    std::string line; std::getline(file, line);
    
    std::unordered_set<char> set;
    for (char c : line) set.insert(c);
    int out = (line.length() - set.size())*6;

    int curr = 0;
    for (int i = 6; i > 0; i--){
        if (set.count(PATTERN[i%6])) {
            out += mod_1based(i%6 - curr, (int)PATTERN.size());
            set.erase(PATTERN[i%6]); curr = i%6;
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