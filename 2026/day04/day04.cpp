#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>

const std::string src = "day04.txt";

/*
    std::vector<std::string> lines;
    for (std::string line; std::getline(file, line);) {
        lines.push_back(line);
        std::cout << line << std::endl;
    }
*/

int getNumUnique(std::string str, char ignore = '?') {
    std::unordered_set<char> set;
    for (char c : str) set.insert(c);
    set.erase(ignore);
    return set.size();
}
int max(int a, int b){
    return (a>b)?a:b;
}

long part1(std::ifstream &file) {
    /*
    Visualize wrapping the barcode after n colors, 
        if each column is the same color it works.
    My initial solution is going to guess and check each number of inputs
        starting from # of unique colors
    */
    int out = 0;
    for (std::string line; std::getline(file, line);) { //each barcode
        std::cout << line << std::endl;
        line += '?'; // shouldve used a map, this is my quick fix
        for (int i = max(1,getNumUnique(line)); i < line.size(); i++) { //guess
            std::string instr(i, '?');
            bool pass = true;
            for (int j = 0; j<line.size() && pass; j++) { //check each char
                if (line[j] == '?') continue;
                if (instr[j%i] == '?') instr[j%i] = line[j];
                if (instr[j%i] != line[j]) pass = false;
            }
            std::cout << i << " " << pass << "  " << instr << std::endl;
            if (pass) {
                std::cout << i << std::endl; out += i; break;
            }
        }
        //return out;
    }


    return out;
}
long part2(std::ifstream &file) {
    /*
    Visualize wrapping the barcode after n colors, 
        if each column is the same color it works.
    My initial solution is going to guess and check each number of inputs
        starting from # of unique colors
    */
    int out = 0;
    std::string line = "";

    
    for (std::string str; std::getline(file, str);) { //each barcode
        line += str;
    }

    std::cout << line << std::endl;
    line += '?'; // shouldve used a map, this is my quick fix
    for (int i = max(1,getNumUnique(line)); i < line.size(); i++) { //guess
        std::string instr(i, '?');
        bool pass = true;
        for (int j = 0; j<line.size() && pass; j++) { //check each char
            if (line[j] == '?') continue;
            if (instr[j%i] == '?') instr[j%i] = line[j];
            if (instr[j%i] != line[j]) pass = false;
        }
        std::cout << i << " " << pass << "  " << instr << std::endl;
        if (pass) {
            std::cout << i << std::endl; out += i; break;
        }
        //return out;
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
