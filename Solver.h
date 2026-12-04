#pragma once
#include "pch.h"
// Include

// Solver
class Solver
{
public:
	virtual std::string SolvePart1(const std::string& input) = 0;
	virtual std::string SolvePart2(const std::string& input) = 0;
};