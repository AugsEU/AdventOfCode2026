#pragma once
#include "pch.h"

std::vector<std::string> SplitString(const std::string& text, const std::string& sep);
std::vector<std::string> AsLines(const std::string& text);
std::vector<int> AsLinesInts(const std::string& text);
std::vector<int> AsCommaInts(const std::string& text);