#include <unordered_map>
#include <iostream>
#include <fstream>
#include <unordered_set>
#include <chrono>

// Can't hash a Square struct as is. need to include an operator== overload and hash 
struct Square {
	int x;
	int y;
	int n;

	bool operator==(const Square& other) const {
		return x == other.x && y == other.y && n == other.n;
	}
};

// quick and lazy hash
struct SquareHash {
	std::size_t operator()(const Square& s) const {
		std::size_t h = s.x;
		h = h * 31 + s.y;
		h = h * 31 + s.n;
		return h;
	}
};

bool is_tree(std::unordered_map<int, std::vector<int>>& coords, int x, int y) {
	const auto& xs = coords[y];
	return std::find(xs.begin(), xs.end(), x) != xs.end();
}

int count_squares(std::unordered_map<int, std::vector<int>> &coords,
	              Square s, 
	              std::unordered_set<Square, SquareHash> &cache) {

	// Check if already counted
	if (!cache.insert(s).second) {
		return 0;
	}

	// Check if 2 x 2
	if (s.n <= 2) {
		if (is_tree(coords, s.x, s.y)
			&& is_tree(coords, s.x + 1, s.y)
			&& is_tree(coords, s.x, s.y + 1)
			&& is_tree(coords, s.x + 1, s.y + 1)) {
			return 1;
		}
		return 0;
	}

	int squares = 0;
	int d = s.n - 1;
	for (int j = 0; j < d; j++) {
		if (is_tree(coords,    s.x + j,     s.y)
			&& is_tree(coords, s.x + d,     s.y + j)
			&& is_tree(coords, s.x + d - j, s.y + d)
			&& is_tree(coords, s.x,         s.y + d - j)) {
			squares += 1;
		}
	}
	return squares +
		count_squares(coords, Square{ s.x, s.y, s.n - 1 }, cache)
		+ count_squares(coords, Square{ s.x + 1, s.y, s.n - 1 }, cache)
		+ count_squares(coords, Square{ s.x, s.y + 1, s.n - 1 }, cache)
		+ count_squares(coords, Square{ s.x + 1, s.y + 1, s.n - 1 }, cache);
}

int main() {
	std::unordered_map<int, std::vector<int>> coords;
	int x = 0;
	int y = 0;

	// Populate coords map
	char next;
	std::ifstream InputFile("input.txt");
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

	std::unordered_set<Square, SquareHash> cache;

	int squares = count_squares(coords, Square{ 0, 0, y + 1 }, cache);
	std::printf("%d\n", squares);
}