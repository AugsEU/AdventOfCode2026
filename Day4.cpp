#include "Day4.h"
#include "pch.h"
#include "UtilityFuncs.h"

#include <algorithm>


enum Color
{
	Red,
	Orange,
	Yellow,
	Green,
	Blue,
	Violet,
	NumColors,
	WildCard = NumColors
};

Color CharToColor(char c)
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
	case '?':
		return Color::WildCard;
	}

	std::abort();
}

// Barcode
struct BarCode
{
	BarCode(const std::string& line)
	{
		for (char c : line)
		{
			mColors.push_back(CharToColor(c));
		}
	}

	BarCode(const BarCode& other)
		: mColors(other.mColors)
	{}

	BarCode(const BarCode& other, long n) // substring
		: mColors{}
	{
		AUG_ASSERT(n <= other.mColors.size(), "Overflow");
		mColors.insert(mColors.end(), other.mColors.begin(), other.mColors.begin() + n);
	}

	BarCode(std::vector<Color>&& data) :
		mColors{std::move(data)}
	{
	}


	static BarCode FromProgram(const BarCode& program, int len)
	{
		std::vector<Color> cols = {};
		for (int i = 0; i < len; ++i)
		{
			cols.push_back(program.mColors[i % program.mColors.size()]);
		}

		return BarCode(std::move(cols));
	}

	bool IsComplete() const
	{
		for (Color c : mColors)
		{
			if (c == Color::WildCard)
				return false;
		}

		return true;
	}

	bool MatchesComplete(const BarCode& other) const
	{
		AUG_ASSERT(other.IsComplete(), "Must pass in complete barcode");
		if (other.mColors.size() != mColors.size())
		{
			return false;
		}

		for (int i = 0; i < mColors.size(); ++i)
		{
			if (mColors[i] != Color::WildCard && mColors[i] != other.mColors[i])
			{
				return false;
			}
		}

		return true;
	}

	std::vector<Color> mColors;
};

long GetMinLengthProgramRecursive(const BarCode& target, BarCode& program)
{
	size_t d = program.mColors.size();
	if (d > target.mColors.size()) // Reached end?
	{
		return std::numeric_limits<int>::max();
	}
	// See if this works
	else if (d > 0)
	{
		BarCode progResult = BarCode::FromProgram(program, target.mColors.size());
		if (target.MatchesComplete(progResult))
		{
			return program.mColors.size();
		}
	}

	long shortest = 10000000;
	AUG_ASSERT(d < target.mColors.size(), "Buf overflow");
	if (target.mColors[d] != Color::WildCard) // Known color don't have to do full search
	{
		program.mColors.push_back(target.mColors[d]);
		shortest = GetMinLengthProgramRecursive(target, program);
		program.mColors.pop_back();
	}
	else // Unknown color
	{
		// Unga bunga try everything...
		program.mColors.push_back(Color::Red);
		for (int i = 0; i < Color::NumColors; ++i)
		{
			program.mColors[program.mColors.size() - 1] = (Color)i;
			shortest = std::min(shortest, GetMinLengthProgramRecursive(target, program));
			if (shortest == program.mColors.size())
			{
				break;
			}
		}
		program.mColors.pop_back();
	}

	return shortest;
}

long SolveLineRecursive(const std::string& line)
{
	BarCode target(line);
	BarCode program({});

	return GetMinLengthProgramRecursive(target, program);
}


// Does a solution of length n exist?
bool SolnOfLengthN(const BarCode& target, long n)
{
	BarCode prog(target, n);

	// Fill in wild cards
	for (int i = 0; i < prog.mColors.size(); ++i)
	{
		if (prog.mColors[i] != Color::WildCard)
		{
			continue;
		}

		// For a wild card to work all steps N spaces aprart must equal the same letter
		long walk = i + n;
		while (walk < target.mColors.size())
		{
			Color targColor = target.mColors[walk];

			if (targColor != Color::WildCard)
			{
				if (prog.mColors[i] == Color::WildCard)
				{
					prog.mColors[i] = targColor;
				}
				else if(prog.mColors[i] != targColor)
				{
					return false;
				}
			}
			walk += n;
		}

		// Walk only found wildcards, set to a random color
		if (prog.mColors[i] == Color::WildCard)
		{
			prog.mColors[i] = Color::Red;
		}
	}

	AUG_ASSERT(prog.IsComplete(), "Incomplete program");

	BarCode completedBarcode = BarCode::FromProgram(prog, (int)target.mColors.size());
	return target.MatchesComplete(completedBarcode);
}

long SolveLineFast(const std::string& line)
{
	BarCode target = BarCode(line);
	for (long i = 1; i <= line.size(); ++i)
	{
		if (SolnOfLengthN(target, i))
		{
			return i;
		}
	}

	std::abort();
}

std::string Day4Solver::SolvePart1(const std::string& input)
{
	InitState();

	std::vector<std::string> lines = AsLines(input);

	long total = 0;
	for (auto& line : lines)
	{
		//long fastSoln = SolveLineFast(line);
		//long slowSoln = SolveLineRecursive(line);
		//AUG_ASSERT(SolveLineFast(line) == SolveLineRecursive(line), "Mismatch %s ~ %ld %ld", line.c_str(), fastSoln, slowSoln);
		long shortestProg = SolveLineFast(line);
		total += shortestProg;
	}

	return std::format("{}", total);
}

std::string Day4Solver::SolvePart2(const std::string& input)
{
	InitState();

	// Unga bunga way to strip line endings
	std::string ungaBunga = {};
	for (char c : input)
	{
		if (c != '\n')
		{
			ungaBunga.push_back(c);
		}
	}

	long total = SolveLineFast(ungaBunga);

	return std::format("{}", total);
}

void Day4Solver::InitState()
{

}

