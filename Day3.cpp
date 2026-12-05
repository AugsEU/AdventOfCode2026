#include "Day3.h"
#include "UtilityFuncs.h"
#include "Grid.h"

#include <algorithm>

bool IsSquare(Grid& grid, Point p0, Point p1, Point p2, Point p3)
{
	float s0 = (p0 - p1).Length();
	float s1 = (p1 - p2).Length();
	float s2 = (p2 - p3).Length();
	float s3 = (p3 - p0).Length();
	AUG_ASSERT(s0 == s1 && s1 == s2 && s2 == s3, "Not a square");

	return grid.At(p0) == '#' &&
		grid.At(p1) == '#' &&
		grid.At(p2) == '#' &&
		grid.At(p3) == '#';
}

std::string Day3Solver::SolvePart1(const std::string& input)
{
	InitState();

	Grid grid = Grid::FromString(input, '.');

	int w = grid.GetWidth();
	int h = grid.GetHeight();

	int numSquares = 0;

	for (int x = 0; x < w; ++x)
	{
		for (int y = 0; y < h; ++y)
		{
			Point tl = Point(x, y);

			if (grid.At(tl) != '#')
				continue;


			int lenToSearch = std::min(w - x, h - y);

			for (int i = 1; i < lenToSearch; ++i)
			{
				Point br = Point(x+i, y+i);
				Point bl = Point(x, y+i);
				Point tr = Point(x+i, y);

				if (IsSquare(grid, tl, tr, br, bl))
				{
					numSquares++;
				}
			}
		}
	}

	return std::format("{}", numSquares);
}

std::string Day3Solver::SolvePart2(const std::string& input)
{
	InitState();

	Grid grid = Grid::FromString(input, '.');

	int w = grid.GetWidth();
	int h = grid.GetHeight();

	int numSquares = 0;

	for (int x = 0; x < w; ++x)
	{
		for (int y = 0; y < h; ++y)
		{
			Point p0 = Point(x, y);

			if (grid.At(p0) != '#')
				continue;

			for (int x2 = 0; x2 < w; ++x2)
			{
				for (int y2 = 0; y2 < h; ++y2)
				{
					if (x2 == x && y2 == y)
						continue;

					Point p1 = Point(x2, y2);

					if (grid.At(p1) != '#')
						continue;

					Point sideVec = p0 - p1;
					
					// Square 1
					{
						Point p2 = p1 + sideVec.Perpendicular();
						Point p3 = p2 + sideVec;

						if (IsSquare(grid, p0, p1, p2, p3))
						{
							numSquares++;
						}
					}

					// Square 2
					{
						Point p2 = p1 - sideVec.Perpendicular();
						Point p3 = p2 + sideVec;

						if (IsSquare(grid, p0, p1, p2, p3))
						{
							numSquares++;
						}
					}
				}
			}
		}
	}

	return std::format("{}", numSquares / 8);
}

void Day3Solver::InitState()
{

}