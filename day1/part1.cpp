#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <utility>

int main() {
	std::string in;
	std::ifstream InputFile("input.txt");

	std::unordered_map<std::string, int> counts;
	while (getline(InputFile, in)) {
		counts[in]++;
	}

	std::vector<std::pair<std::string, int>> sortedCounts;
	sortedCounts.reserve(counts.size());
	for (const auto &entry : counts) {
		sortedCounts.push_back({entry.first, entry.second});
	}

	std::sort(sortedCounts.begin(), sortedCounts.end(),
		[](const std::pair<std::string, int> &a,
		   const std::pair<std::string, int> &b) {
				return a.second > b.second;
		});

	std::cout << sortedCounts[0].first << '\n';
	std::cout << sortedCounts[1].first << '\n';
	std::cout << sortedCounts[2].first << '\n';

	std::cout << stoi(sortedCounts[0].first) * stoi(sortedCounts[1].first) * stoi(sortedCounts[2].first) << '\n';

	InputFile.close();
}
