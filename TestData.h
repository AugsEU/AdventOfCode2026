#pragma once
#include "pch.h"

// Types
struct TestData
{
	TestData(const char* i, const char* e1, const char* e2) :
		input(i),
		expected{e1, e2}
	{
	}

	std::string input;
	std::array<std::string,2> expected;
};

//Public func
const std::array<TestData, 12>& GetTestData();
