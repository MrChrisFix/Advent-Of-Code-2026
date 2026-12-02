#include "../general.h"

int colorToNum(char color)
{
	if (color == 'r')
		return 1;
	else if (color == 'o')
		return 2;
	else if (color == 'y')
		return 3;
	else if (color == 'g')
		return 4;
	else if (color == 'b')
		return 5;
	else if (color == 'v')
		return 6;
	else
		throw - 1;
}

auto sorter = [](const char a, const char b) {
	auto aNum = colorToNum(a);
	auto bNum = colorToNum(b);

	return aNum > bNum;
	};

int pathCalc(std::string program)
{
	int current = 1;
	int path = 0;
	for (char color : program)
	{
		int next = colorToNum(color);
		int dist = (6 + next - current) % 6;
		path += dist == 0 ? 6 : dist;
		current = next;
	}
	return path;
}

void Day2(stringstream& input)
{
	std::string inputString = input.str();
	cout << "Part 1 result is: " << pathCalc(inputString) << endl;

	std::string part2Str = inputString;
	std::ranges::sort(part2Str, sorter);
	auto rPos = part2Str.find('r');
	if (rPos != part2Str.npos)
	{
		auto Rs = part2Str.substr(rPos);
		part2Str.erase(rPos);
		part2Str = Rs + part2Str;
	}
	cout << "Part 2 result is: " << pathCalc(part2Str) << endl << endl;

	return;
}