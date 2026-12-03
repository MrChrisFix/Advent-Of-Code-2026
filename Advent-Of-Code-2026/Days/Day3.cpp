#include "../general.h"

void Day3(stringstream& input)
{
	std::vector<std::string> map;

	while (!input.eof())
	{
		std::string line;
		input >> line;
		map.push_back(line);
	}

	int part1Squares = 0;
	int rotatedSquares = 0;

	for (int row = 0; row < map.size(); row++)
	{
		for (int col = 0; col < map[row].size(); col++)
		{
			if (map[row][col] == '.')
				continue;

			for (int side = 1; side < std::min(map.size() - row, map[row].size() - col); side++)
			{
				if (map[row][col + side] == '#' &&
					map[row + side][col + side] == '#' &&
					map[row + side][col] == '#')
				{
					part1Squares++;
				}

				// Part 2 squares
				for (int down = 1; down < std::min(col + 1, (int)map.size() - row); down++)
				{
					if (row + side + down < map.size() &&
						map[row + down][col + side] == '#' &&
						map[row + side + down][col + side - down] == '#' &&
						map[row + side][col - down] == '#')
					{
						rotatedSquares++;
					}
				}
			}
		}
	}

	cout << "Part 1 result is: " << part1Squares << endl;
	cout << "Part 2 result is: " << part1Squares + rotatedSquares << endl << endl;

	return;
}