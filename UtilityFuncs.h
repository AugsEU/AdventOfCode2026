#pragma once
#include "pch.h"

bool IsDigit(char c);

template<typename T>
size_t NumDigits(T t)
{
	size_t r = 0;
	do
	{
		r++;
		t /= 10;
	} while (t > 0);
	return r;
}

std::vector<std::string> SplitString(const std::string& text, const std::string& sep);
std::vector<std::string> AsLines(const std::string& text);
std::vector<int> AsLinesInts(const std::string& text);
std::vector<int> AsCommaInts(const std::string& text);