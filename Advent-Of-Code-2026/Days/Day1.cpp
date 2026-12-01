#include "../general.h"
#include <map>

void Day1(stringstream& input)
{
	std::map<uint64_t, uint64_t> idCount;

	while (!input.eof())
	{
		int id;
		input >> id;
		idCount[id]++;
	}

	std::vector<std::pair<uint64_t, uint64_t>> sorted(idCount.begin(), idCount.end());
	std::ranges::sort(sorted, [](std::pair<uint64_t, uint64_t> a, std::pair<uint64_t, uint64_t> b) { return a.second > b.second; });

	uint64_t part1 = sorted[0].first * sorted[1].first * sorted[2].first;

	size_t size = sorted.size();
	uint64_t part2 = sorted[size - 1].first * sorted[size - 2].first * sorted[size - 3].first;

	cout << "Part 1 result is: " << part1 << endl;
	cout << "Part 2 result is: " << part2 << endl << endl;

	return;
}