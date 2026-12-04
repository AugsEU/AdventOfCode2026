#include "Day1.h"
#include "UtilityFuncs.h"

std::string Day1Solver::SolvePart1(const std::string& input)
{
	InitState();
	std::vector<std::string> lines = AsLines(input);
	std::unordered_map<std::string, int> idCounts = {};

	for (int i = 0; i < lines.size(); ++i)
	{
		auto findIt = idCounts.find(lines[i]);
		if (findIt != idCounts.end())
		{
			findIt->second += 1;
		}
		else
		{
			idCounts.insert(std::make_pair(lines[i], 1));
		}
	}

	int numExtract = 3;
	long result = 1;
	for (int e = 0; e < numExtract; e++)
	{
		int maxValue = 0;

		auto largestIt = std::max_element (idCounts.begin(), idCounts.end(),
			[](const auto& p1, const auto& p2) {
				return p1.second < p2.second;
			});

		AUG_LOG("Largest %s", largestIt->first.c_str());
		result *= (long)std::stoi(largestIt->first);
		idCounts.erase(largestIt);
	}

	return std::format("{}", result);
}

std::string Day1Solver::SolvePart2(const std::string& input)
{
	InitState();
	std::vector<std::string> lines = AsLines(input);
	std::unordered_map<std::string, int> idCounts = {};

	for (int i = 0; i < lines.size(); ++i)
	{
		auto findIt = idCounts.find(lines[i]);
		if (findIt != idCounts.end())
		{
			findIt->second += 1;
		}
		else
		{
			idCounts.insert(std::make_pair(lines[i], 1));
		}
	}

	int numExtract = 3;
	long result = 1;
	for (int e = 0; e < numExtract; e++)
	{
		int maxValue = 0;

		auto largestIt = std::max_element(idCounts.begin(), idCounts.end(),
			[](const auto& p1, const auto& p2) {
				return p1.second > p2.second;
			});

		AUG_LOG("Smallest %s", largestIt->first.c_str());
		result *= (long)std::stoi(largestIt->first);
		idCounts.erase(largestIt);
	}

	return std::format("{}", result);
}

void Day1Solver::InitState()
{

}