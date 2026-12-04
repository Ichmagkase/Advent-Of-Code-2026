#include <iostream>
#include <string>
#include <fstream>
#include <unordered_map>
#include <algorithm>
#include <vector>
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
	for (const auto& entry : counts) {
		sortedCounts.push_back({ entry.first, entry.second });
	}

	std::sort(sortedCounts.begin(), sortedCounts.end(),
		[](const std::pair<std::string, int>& a,
		   const std::pair<std::string, int>& b) {
				return a.second > b.second;
		});

	int last = sortedCounts.size() - 1;
	std::cout << sortedCounts[last].first << '\n';
	std::cout << sortedCounts[last - 1].first << '\n';
	std::cout << sortedCounts[last - 2].first << '\n';

	std::cout << stoi(sortedCounts[last].first) * stoi(sortedCounts[last - 1].first) * stoi(sortedCounts[last - 2].first) << '\n';

	InputFile.close();
}