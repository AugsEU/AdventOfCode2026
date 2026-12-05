#pragma once
// Include
#include "pch.h"
#include "Point.h"

// Grid
class Grid
{
public:
	Grid(std::vector<char>&& data, char oob, int width);
	Grid(Grid& other);

	static Grid FromString(std::string str, char oob);

	int GetWidth();
	int GetHeight();

	char At(Point p);
	void Set(Point p, char c);

private:
	std::vector<char> mData;
	int mWidth;
	char mOobDefault = '.';

};