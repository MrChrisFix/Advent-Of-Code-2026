#include "../general.h"
#include <unordered_set>

namespace Options
{
	void backspace(std::string& value)
	{
		value.pop_back();
		if (value.empty())
			value = "0";
	}
	void toOctal(std::string& value)
	{
		stringstream temp;
		temp << std::oct << stoull(value);
		auto tempStr = temp.str();
		if (tempStr.size() <= 4)
			value = tempStr;
	}
	void convert(std::string& value, char from, char to)
	{
		std::ranges::for_each(value, [from, to](char& c) { if (c == from) c = to; });
	}
	void append(std::string& value, char val)
	{
		if (value == "0")
		{
			value = std::string{ val };
		}
		else if (value.size() < 4)
		{
			value += val;
		}
	}
	void multiply(std::string& value, char by)
	{
		uint64_t numVal = stoull(value);
		numVal *= (by - '0');
		if (numVal < 10000)
		{
			value = to_string(numVal);
		}
	}
	void divide(std::string& value, char by)
	{
		uint64_t numVal = stoull(value);
		numVal /= (by - '0');
		value = to_string(numVal);
	}
};

uint64_t runInstruction(std::string instruction, uint64_t initValue = 0)
{
	std::string value = to_string(initValue);
	if (instruction == "[oct]")
		Options::toOctal(value);
	else if (instruction == "[bksp]")
		Options::backspace(value);
	else if (instruction.find('*') != instruction.npos)
		Options::multiply(value, instruction[2]);
	else if (instruction.find('/') != instruction.npos)
		Options::divide(value, instruction[2]);
	else if (instruction.find('-') != instruction.npos)
		Options::convert(value, instruction[1], instruction[4]);
	else
		Options::append(value, instruction[1]);

	return stoull(value);
}

uint64_t Day5_Part1(stringstream& input)
{
	vector<string> instructions;
	while (!input.eof())
	{
		string intr;
		input >> intr;
		instructions.push_back(intr);
	}

	std::unordered_set<uint64_t> values;

	for (const auto& inst1 : instructions)
	{
		auto val1 = runInstruction(inst1);
		values.insert(val1);
		for (const auto& inst2 : instructions)
		{
			auto val2 = runInstruction(inst2, val1);
			values.insert(val2);
			for (const auto& inst3 : instructions)
			{
				values.insert(runInstruction(inst3, val2));
			}
		}
	}

	uint64_t sum = 0;
	for (const auto& val : values)
		sum += val;

	return sum;
}

uint64_t Day5_Part2(stringstream& input)
{
	vector<string> instructions;
	while (!input.eof())
	{
		string intr;
		input >> intr;
		instructions.push_back(intr);
	}

	std::unordered_set<uint64_t> values;
	std::unordered_set<uint64_t> prevNewValues;

	// Initial values
	for (const auto& instr : instructions)
	{
		prevNewValues.insert(runInstruction(instr));
	}

	std::unordered_set<uint64_t> newValues;
	while (!prevNewValues.empty())
	{
		for (const auto& val : prevNewValues)
		{
			for (const auto& instr : instructions)
			{
				auto value = runInstruction(instr, val);
				if (!values.contains(value))
					newValues.insert(value);
			}
		}
		values.insert(prevNewValues.begin(), prevNewValues.end());
		prevNewValues = newValues;
		std::erase_if(prevNewValues, [&values](const uint64_t& val) { return values.contains(val); });
	}

	uint64_t sum = 0;
	for (const auto& val : values)
		sum += val;

	return sum;
}


void Day5(stringstream& input)
{
	cout << "Part 1 result is: " << Day5_Part1(input) << endl;
	input.seekg(0);
	cout << "Part 2 result is: " << Day5_Part2(input) << endl << endl;

	return;
}