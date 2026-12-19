#include <fstream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
	char next;
	std::ifstream InputFile("input.txt");
	// std::vector<std::pair<int, int>> coords;
	std::unordered_map<int, std::vector<int>> coords;
	int x = 0;
	int y = 0;

	// Populate coords vector
	while (InputFile.get(next)) {
		if (next == '\n') {
			x = 0;
			++y;
			continue;
		}
		if (next == '#') {
			coords[y].push_back(x);
		}
		++x;
	}

    // print out ordered pairs for all existing trees
	for (const auto& [y, xs] : coords) {
		std::printf("%d: ", y);
		for (const auto x : xs) {
			std::printf("%d, ", x);
		}
		std::printf("\n");
	}

	int squares = 0;

	// alot of redundancy in these loops (did not read the problem right the first time, fixed my previous solution). 
	// Will clean up later maybe.
	for (auto i = coords.begin(); i != coords.end(); ) {
		const auto [y, xs] = *i; // Use structured binding to make copies of y and x's in current pair
		i = coords.erase(i);
		for (const auto& [other_y, other_xs] : coords) {
			for (int x1 = 0; x1 < xs.size(); ++x1) {
				for (int x2 = x1 + 1; x2 < xs.size(); ++x2) {
					if (std::abs(other_y - y) == xs[x2] - xs[x1]) { 
						if ((std::find(other_xs.begin(), other_xs.end(), xs[x1]) != other_xs.end())
							&& std::find(other_xs.begin(), other_xs.end(), xs[x2]) != other_xs.end()) {
							++squares;
						}
					}
				}
			}
		}
	}

	std::printf("\n%d\n", squares);
}