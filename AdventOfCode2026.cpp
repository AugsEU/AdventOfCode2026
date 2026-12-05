// Include
#include "pch.h"
#include "Solver.h"
#include "TestData.h"

#include <iostream>
#include <fstream>

#include <utility>

#include "Day1.h"
#include "Day2.h"
#include "Day3.h"
#include "Day4.h"
#include "Day5.h"
#include "Day6.h"
#include "Day7.h"
#include "Day8.h"
#include "Day9.h"
#include "Day10.h"
#include "Day11.h"
#include "Day12.h"


// Constants
const char* INPUTS_PATH = R"(C:\Users\Augus\Documents\Programming\AdventOfCode2026\Inputs)";
const int CURR_DAYS[] = { 3 };
const int CURR_PARTS[] = { 1, 2 };

const int SKIP_TEST = false;


// Pre decl
void SolveDayPart(int day, int part);
std::string ReadInput(int day, int part);
std::unique_ptr<Solver> CreateSolver(int day);
void CheckTest(const std::string& answer, const std::string& expected);

// Main
int main()
{
	AUG_LOG("BEGIN");

	Solver* solvers[] = {
		nullptr
	};

	for (int d = 0; d < ARRAY_LENGTH(CURR_DAYS); ++d)
	{
		int day = CURR_DAYS[d];
		for (int p = 0; p < ARRAY_LENGTH(CURR_PARTS); ++p)
		{
			int part = CURR_PARTS[p];
			SolveDayPart(day, part);
		}
	}

	while (true) {}
}

void SolveDayPart(int day, int part)
{
	AUG_LOG("Solving day=%d | part=%d", day, part);

	// Test data
	const TestData& testData = GetTestData()[day-1];

	std::string inputText = ReadInput(day, part);

	std::unique_ptr<Solver> solver = CreateSolver(day);

	if (part < 2)
	{
		AUG_LOG("================================== PART 1");
		if (!SKIP_TEST)
		{
			std::string part1TestSoln = solver->SolvePart1(testData.input);
			CheckTest(part1TestSoln, testData.expected[0]);
		}
		std::string part1Soln = solver->SolvePart1(inputText);

		AUG_LOG("==================================");
		AUG_LOG("    Part 1: %s", part1Soln.c_str());
		AUG_LOG("==================================\n");
	}
	else
	{
		AUG_LOG("================================== PART 2");
		if (!SKIP_TEST)
		{
			std::string part2TestSoln = solver->SolvePart2(testData.input);
			CheckTest(part2TestSoln, testData.expected[1]);
		}
		std::string part2Soln = solver->SolvePart2(inputText);

		AUG_LOG("==================================");
		AUG_LOG("    Part 2: %s", part2Soln.c_str());
		AUG_LOG("==================================\n");
	}
}

std::string ReadInput(int day, int part)
{
	// std::string altFileName = std::format("{}/Day{}-{}.txt", INPUTS_PATH, day, part);
	std::string fileName = std::format("{}/Day{}.txt", INPUTS_PATH, day);

	std::ifstream inputFile(fileName);
	
	std::string content((std::istreambuf_iterator<char>(inputFile)),
		(std::istreambuf_iterator<char>()));

	return content;
}

std::unique_ptr<Solver> CreateSolver(int day)
{
	switch (day)
	{
	case 1:
		return std::make_unique<Day1Solver>();
	case 2:
		return std::make_unique<Day2Solver>();
	case 3:
		return std::make_unique<Day3Solver>();
	case 4:
		return std::make_unique<Day4Solver>();
	case 5:
		return std::make_unique<Day5Solver>();
	case 6:
		return std::make_unique<Day6Solver>();
	case 7:
		return std::make_unique<Day7Solver>();
	case 8:
		return std::make_unique<Day8Solver>();
	case 9:
		return std::make_unique<Day9Solver>();
	case 10:
		return std::make_unique<Day10Solver>();
	case 11:
		return std::make_unique<Day11Solver>();
	case 12:
		return std::make_unique<Day12Solver>();
	default:
		break;
	}

	std::abort();
}

void CheckTest(const std::string& answer, const std::string& expected)
{
	if (answer == expected)
	{
		AUG_LOG("TEST PASSED: %s", answer.c_str());
	}
	else
	{
		AUG_LOG("TEST FAILED: got %s, expected %s", answer.c_str(), expected.c_str());
	}
}