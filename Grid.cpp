// Include
#include "Grid.h"
#include "UtilityFuncs.h"

Grid::Grid(std::vector<char>&& data, char oob, int width) :
	mData{std::move(data)},
	mOobDefault(oob),
	mWidth(width)
{

}

Grid::Grid(Grid& other) :
	mData(other.mData),
	mOobDefault(other.mOobDefault),
	mWidth(other.mWidth)
{

}

Grid Grid::FromString(std::string str, char oob)
{
	std::vector<std::string> lines = AsLines(str);

	int width = 0;
	std::vector<char> data = {};
	for (auto& line : lines)
	{
		if (line.length() == 0) continue;

		if (width == 0)
		{
			width = (int)line.length();
		}
		else
		{
			AUG_ASSERT(width == (int)line.length(), "Non-zero line |%s| doesn't match grid", line.c_str());
		}

		data.insert(data.end(), line.begin(), line.end());
	}

	return Grid(std::move(data), oob, width);
}

int Grid::GetWidth()
{
	return mWidth;
}

int Grid::GetHeight()
{
	AUG_ASSERT(mData.size() % mWidth == 0, "Irregular grid");
	return mData.size() / mWidth;
}

char Grid::At(Point p)
{
	size_t idx = p.mX + mWidth * p.mY;
	if (p.mX < 0 || p.mY < 0 || p.mX >= GetWidth() || idx >= mData.size())
	{
		return mOobDefault;
	}

	return mData[idx];
}

void Grid::Set(Point p, char c)
{
	size_t idx = p.mX + mWidth * p.mY;
	if (p.mX < 0 || p.mY < 0 || p.mX >= GetWidth() || idx >= mData.size())
	{
		return;
	}

	mData[idx] = c;
}