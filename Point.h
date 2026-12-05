#pragma once
// Include
#include "pch.h"


// Point
struct Point
{
	Point(int x, int y) :
		mX(x), mY(y) {}

	Point& operator+=(Point other)
	{
		mX += other.mX;
		mY += other.mY;
		return *this;
	}

	Point operator+(Point other)
	{
		return Point(other.mX + mX, other.mY + mY);
	}

	Point& operator-=(Point other)
	{
		mX -= other.mX;
		mY -= other.mY;
		return *this;
	}

	Point operator-(Point other)
	{
		return Point(mX - other.mX, mY - other.mY);
	}

	Point Perpendicular()
	{
		return Point(-mY, mX);
	}

	float Length()
	{
		return std::sqrtf((float)mX * (float)mX + (float)mY * (float)mY);
	}

	int mX;
	int mY;
};