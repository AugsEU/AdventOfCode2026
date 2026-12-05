#include "UtilityFuncs.h"


bool IsDigit(char c)
{
	return c == '0'
		|| c == '1'
		|| c == '2'
		|| c == '3'
		|| c == '4'
		|| c == '5'
		|| c == '6'
		|| c == '7'
		|| c == '8'
		|| c == '9';
}

std::vector<std::string> SplitString(const std::string& text, const std::string& sep)
{
	std::vector<std::string> result;

	size_t prevPos = 0;
	size_t pos = 0;

	while ((pos = text.find(sep, pos)) != std::string::npos)
	{
		result.push_back(text.substr(prevPos, pos-prevPos));
		pos += 1;
		prevPos = pos;
	}

	if (prevPos < text.size())
	{
		result.push_back(text.substr(prevPos, text.size() - prevPos));
	}

	return result;
}

std::vector<std::string> AsLines(const std::string& text)
{
	return SplitString(text, "\n");
}

std::vector<int> AsLinesInts(const std::string& text)
{
	std::vector<std::string> lines = AsLines(text);

	std::vector<int> result(lines.size());

	for (size_t i = 0; i < lines.size(); ++i)
	{
		result.push_back(std::stoi(lines[i]));
	}

	return result;
}

std::vector<int> AsCommaInts(const std::string& text)
{
	std::vector<std::string> lines = SplitString(text, ",");

	std::vector<int> result(lines.size());

	for (size_t i = 0; i < lines.size(); ++i)
	{
		result.push_back(std::stoi(lines[i]));
	}

	return result;
}