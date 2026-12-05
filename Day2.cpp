#include "Day2.h"
#include "UtilityFuncs.h"

#include <algorithm>

std::string Day2Solver::SolvePart1(const std::string& input)
{
	InitState();

	Color curr = Color::Red;

	int dist = 0;
	for (char c : input)
	{
		Color progColor = CharToColor(c);

		int currInt = (int)curr;
		int progInt = (int)progColor;

		if (currInt < progInt)
		{
			dist += progInt - currInt;
		}
		else
		{
			dist += (progInt + (int)Color::NumColors) - currInt;
		}

		curr = progColor;
	}

	return std::format("{}", dist);
}

std::string Day2Solver::SolvePart2(const std::string& input)
{
	InitState();

	// Rearrange prog
	std::vector<Color> prog;
	for (char c : input)
	{
		Color progColor = CharToColor(c);
		prog.push_back(progColor);
	}

	auto rankColor = [](Color c) -> int
		{
			if (c == Color::Red) return 0;

			return (int)Color::NumColors - (int)c;
		};


	std::sort(prog.begin(), prog.end(), [rankColor](auto& a, auto& b)
		{
			return rankColor(a) < rankColor(b);
		});

	// Walk program
	Color curr = Color::Red;
	int dist = 0;
	for (Color progColor : prog)
	{
		int currInt = (int)curr;
		int progInt = (int)progColor;

		if (currInt < progInt)
		{
			dist += progInt - currInt;
		}
		else
		{
			dist += (progInt + (int)Color::NumColors) - currInt;
		}

		curr = progColor;
	}

	return std::format("{}", dist);
}

void Day2Solver::InitState()
{

}


Day2Solver::Color Day2Solver::CharToColor(char c)
{
	switch (c)
	{
	case 'r':
	case 'R':
		return Color::Red;
	case 'o':
	case 'O':
		return Color::Orange;
	case 'y':
	case 'Y':
		return Color::Yellow;
	case 'g':
	case 'G':
		return Color::Green;
	case 'b':
	case 'B':
		return Color::Blue;
	case 'v':
	case 'V':
		return Color::Violet;
	}

	std::abort();
}