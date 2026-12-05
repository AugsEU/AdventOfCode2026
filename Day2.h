#pragma once
#include "pch.h"
#include "Solver.h"

class Day2Solver : public Solver
{
	enum Color
	{
		Red,
		Orange,
		Yellow,
		Green,
		Blue,
		Violet,
		NumColors
	};

public:
	Day2Solver() { InitState(); }

	std::string SolvePart1(const std::string& input) override;
	std::string SolvePart2(const std::string& input) override;

private:
	void InitState();

	Color CharToColor(char c);
};