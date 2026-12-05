#pragma once
#include "pch.h"
#include "Solver.h"

class Day12Solver : public Solver
{
public:
	Day12Solver() { InitState(); }

	std::string SolvePart1(const std::string& input) override;
	std::string SolvePart2(const std::string& input) override;

private:
	void InitState();
};