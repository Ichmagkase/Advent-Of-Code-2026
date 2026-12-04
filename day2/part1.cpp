#include <fstream>
#include <iostream>
#include <unordered_map>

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
    char next;
    int pos = 0;
    int totalDistance = 0;
    std::ifstream ProblemInput("input.txt");
    while (ProblemInput.get(next)) {
        if (next == '\n') {
            break;
        }
        std::cout << "Next position: " << inds[next] << "(" << next << ")" << std::endl;
        int dist = distance(pos, inds[next], 6);
        std::cout << "Distance: " << dist << std::endl;
        totalDistance += dist;
        pos = inds[instructions];
    }
    std::cout << totalDistance << std::endl;
    ProblemInput.close();
}