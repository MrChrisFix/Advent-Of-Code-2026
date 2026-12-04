#include "../general.h"

#include <algorithm>
#include <unordered_set>
#include <ranges>

bool isOk(const int duplications, const int patternSize, const std::string& code)
{
	for (int col = 0; col < patternSize; col++)
	{
		std::unordered_set<char> codes;
		for (int row = 0; row < duplications; row++)
		{
			if (code.size() > row * patternSize + col)
				codes.insert(code[row * patternSize + col]);
		}
		codes.erase('?');
		if (codes.size() > 1)
			return false;
	}
	return true;
}

std::string duplicateText(const std::string& pattern, int times)
{
	std::string result;
	for (int i = 0; i < times; i++)
	{
		result += pattern;
	}
	return result;
}

int testBarcode(const std::string& code)
{
	std::string pattern;

	int patternSize;
	for (patternSize = 1; patternSize < code.size(); patternSize++)
	{
		pattern = code.substr(0, patternSize);
		int duplications = std::ceil(1.f * code.size() / pattern.size());
		std::string newTest = duplicateText(pattern, duplications);
		if (isOk(duplications, patternSize, code))
			break;
	}

	return patternSize;
}

void Day4(stringstream& input)
{
	//Part 1
	int part1 = 0;
	std::string barcode;
	while (getline(input, barcode))
	{
		part1 += testBarcode(barcode);
	}
	cout << "Part 1 result is: " << part1 << endl;
	input.seekg(0);

	//Part 2
	auto allBarcodes = input.str();
	std::erase_if(allBarcodes, [](char c) { return c == '\n'; });
	int part2 = testBarcode(allBarcodes);
	cout << "Part 2 result is: " << part2 << endl << endl;

	return;
}
