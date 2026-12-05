// Include
#include "TestData.h"


// Constants
static std::array<TestData, 12> gTestData = {
// Day 1
TestData(R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)",
"186276", "193050" ),
// Day 2
TestData(R"(roygbvroygbvroygbv)",
"23", "103"),
// Day 3
TestData(R"(#..#..#
.......
.......
#..#..#
.......
.......
#..#..#)",
"5", "6"),
// Day 4
TestData(R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)",
"16", "29"),
// Day 5
TestData(R"([9] [*9] [/2] [1->9] [oct] [bksp])",
"4268", "35332647"),
// Day 6
TestData(R"()",
"", ""),
// Day 7
TestData(R"()",
"", ""),
// Day 8
TestData(R"()",
"", ""),
// Day 9
TestData(R"()",
"", ""),
// Day 10
TestData(R"()",
"", ""),
// Day 11
TestData(R"()",
"", ""),
// Day 12
TestData(R"()",
"", ""),
};

// Public functs
const std::array<TestData, 12>& GetTestData()
{
	return gTestData;
}