#include <fstream>
#include <iostream>
#include <unordered_map>
#include <algorithm>
#include <vector>

// Clockwise distance between two zero index positions in a circular array of size n
int distance(int start, int stop, int n) {
    if (stop == start) {
        return n;
    }
    return (stop - start + n) % n;
}

int main() {
    std::unordered_map<char, int> inds{
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };
    std::unordered_map<char, int> inst_sorted{
        {'r', 0},
        {'v', 1},
        {'b', 2},
        {'g', 3},
        {'y', 4},
        {'o', 5}
    };
    char next;
    int pos = 0;
    int totalDistance = 0;
    std::ifstream ProblemInput("input.txt");
    std::vector<char> instructions;
    while (ProblemInput.get(next)) {
        if (next == '\n') {
            break;
        }
        instructions.push_back(next);
    }
    std::sort(instructions.begin(), instructions.end(),
        [&](const char a, const char b) {
            return inst_sorted[a] < inst_sorted[b];
        });
    
    for (char instruction : instructions) {
        std::cout << "Next position: " << inds[instruction] << "(" << instruction << ")" << std::endl;
        int dist = distance(pos, inds[instruction], 6);
        std::cout << "Distance: " << dist << std::endl;
        totalDistance += dist;
        pos = inds[instruction];
    }
    std::cout << totalDistance << std::endl;
    ProblemInput.close();
}