#include "DaysExecutor.h"
#include <fstream>

StartParams DaysExecutor::getParamsFromUser()
{
	StartParams params;
	char ans;
	int day;
	cout << "Which day would you like to do? [1-12] ";
	cin >> day;

	if (day < 1 || day > 12)
	{
		cout << "Wrong number!\n";
		throw -1;
	}

	cout << "Should the calculations use test values? [Y/N] ";
	cin >> ans;

	params.day = day;
	params.useTestValues = (ans == 'y' || ans == 'Y');

	return params;
}

DaysExecutor::DaysExecutor(StartParams params)
{
	this->day = params.day;
	this->doAll = params.doAllDays;
	this->useTestVal = params.useTestValues;
}

void DaysExecutor::execute()
{
	if (doAll)
	{
		for (int i = 1; i <= 12; i++)
		{
			doDay(i);
		}
	}
	else
	{
		doDay(day);
	}

}


stringstream DaysExecutor::readInput(int dayNumber)
{
	stringstream ss;
	string filePath = "Inputs/Day";
	filePath += to_string(dayNumber);
	if (this->useTestVal)
		filePath += "Test";
	filePath += ".txt";

	ifstream file(filePath);

	if (!file.good())
	{
		throw - 3;
	}

	if (file.is_open())
	{
		ss << file.rdbuf();
		file.close();
	}
	else
		throw - 3;

	return ss;
}

void DaysExecutor::doDay(int dayNumber)
{
	stringstream input = readInput(dayNumber);

	switch (dayNumber)
	{
	case 1:
		Day1(input);
		break;
	case 2:
		Day2(input);
		break;
	case 3:
		Day3(input);
		break;
	case 4:
		Day4(input);
		break;
	case 5:
		Day5(input);
		break;
	case 6:
		Day6(input);
		break;
	case 7:
		Day7(input);
		break;
	case 8:
		Day8(input);
		break;
	case 9:
		Day9(input);
		break;
	case 10:
		Day10(input);
		break;
	case 11:
		Day11(input);
		break;
	case 12:
		Day12(input);
		break;

	default:
		break;
	}
}
