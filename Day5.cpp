#include "Day5.h"
#include "UtilityFuncs.h"

#include <algorithm>

// Types
using McState = uint64_t;

// Classes
class McAction
{
public:
	virtual McState Perform(McState state) const = 0;
};

using ActionList = std::vector<std::unique_ptr<McAction>>;

// [A]
class McPushNum : public McAction
{
public:
	McPushNum(McState num) : mNum(num) 
	{
		AUG_ASSERT(num < 10, "Assumes single digit");
	}

	McState Perform(McState state) const override
	{
		McState next = state;
		if (next == 0)
		{
			next = mNum;
		}
		else
		{
			next *= 10;
			next += mNum;
		}

		return NumDigits(next) <= 4 ? next : state;
	}

	McState mNum;
};

// [*A]
class McMultNum : public McAction
{
public:
	McMultNum(McState num) : mNum(num)
	{
	}

	McState Perform(McState state) const override
	{
		McState next = state * mNum;
		return NumDigits(next) <= 4 ? next : state;
	}

	McState mNum;
};

// [/A]
class McDivNum : public McAction
{
public:
	McDivNum(McState num) : mNum(num)
	{
		AUG_ASSERT(num != 0, "Div by 0");
	}

	McState Perform(McState state) const override
	{
		return state / mNum;
	}

	McState mNum;
};

// [A->B]
class McReplace : public McAction
{
public:
	McReplace(McState a, McState b) : mA(a), mB(b)
	{
		AUG_ASSERT(a < 10 && b < 10, "Assumes single digit");
	}

	McState Perform(McState state) const override
	{
		McState next = 0;
		McState digitIdx = 1;
		do
		{
			McState digit = state % 10;
			if (digit == mA)
				digit = mB;

			next += digitIdx * digit;
			digitIdx *= 10;
			state /= 10;

		} while (state > 0);

		return next;
	}

	McState mA;
	McState mB;
};

// [oct]
class McOct : public McAction
{
public:
	McState Perform(McState state) const override
	{
		McState next = 0;
		McState digitIdx = 1;
		do
		{
			McState octit = state % 8;

			next += digitIdx * octit;
			digitIdx *= 10;
			state /= 8;
		} while (state > 0);

		return NumDigits(next) <= 4 ? next : state;
	}
};

// [bksp]
class McBackspace : public McAction
{
public:
	McState Perform(McState state) const override
	{
		return state / 10;
	}
};


ActionList ParseActions(const std::string& input)
{
	ActionList result = {};
	std::string numStr1 = "";
	std::string numStr2 = "";
	for (int i = 0; i < input.size(); ++i)
	{
		char c = input[i];
		if (c == '[')
		{
			numStr1.clear();
			numStr2.clear();
			c = input[++i];
			if (IsDigit(c)) // [A] or [A->B]
			{
				numStr1.push_back(c);
				c = input[++i];
				if (c == ']')
				{
					result.push_back(std::make_unique<McPushNum>(std::stoi(numStr1)));
				}
				else
				{
					AUG_ASSERT(c == '-', "Unknown parse");
					c = input[++i];
					AUG_ASSERT(c == '>', "Unknown parse");
					c = input[++i];
					AUG_ASSERT(IsDigit(c), "Unknown parse");
					numStr2.push_back(c);
					result.push_back(std::make_unique<McReplace>(std::stoi(numStr1), std::stoi(numStr2)));
				}
			}
			else if (c == '*') // [*A]
			{
				c = input[++i];
				AUG_ASSERT(IsDigit(c), "Unknown parse");
				numStr1.push_back(c);
				result.push_back(std::make_unique<McMultNum>(std::stoi(numStr1)));
			}
			else if (c == '/') // [/A]
			{
				c = input[++i];
				AUG_ASSERT(IsDigit(c), "Unknown parse");
				numStr1.push_back(c);
				result.push_back(std::make_unique<McDivNum>(std::stoi(numStr1)));
			}
			else if (c == 'o') // [oct]
			{
				c = input[++i];
				AUG_ASSERT(c == 'c', "Unknown parse");
				c = input[++i];
				AUG_ASSERT(c == 't', "Unknown parse");

				result.push_back(std::make_unique<McOct>());
			}
			else if (c == 'b') // [bksp]
			{
				c = input[++i];
				AUG_ASSERT(c == 'k', "Unknown parse");
				c = input[++i];
				AUG_ASSERT(c == 's', "Unknown parse");
				c = input[++i];
				AUG_ASSERT(c == 'p', "Unknown parse");

				result.push_back(std::make_unique<McBackspace>());
			}

			c = input[++i];
			AUG_ASSERT(c = ']', "Unknown parse");
		}
	}

	return result;
}

void SearchStates(const ActionList& actions, McState currState, int depth, std::unordered_set<McState>& output)
{
	auto added = output.insert(currState);
	if (depth == 0 || !added.second) // Depth ran out or we have already explored this state
	{
		return;
	}

	for (int i = 0; i < actions.size(); ++i)
	{
		McState newState = actions[i]->Perform(currState);

		SearchStates(actions, newState, depth - 1, output);
	}
}

void FindAll(const ActionList& actions, std::unordered_set<McState>& output)
{
	std::deque<McState> toSearch = { 0 };
	output = { 0 };

	while (toSearch.size() > 0)
	{
		McState currState = toSearch.back();
		toSearch.pop_back();

		for (int i = 0; i < actions.size(); ++i)
		{
			McState newState = actions[i]->Perform(currState);

			auto added = output.insert(newState);

			if (added.second == true)
			{
				toSearch.push_back(newState);
			}
		}
	}

}

std::string Day5Solver::SolvePart1(const std::string& input)
{
	InitState();

	ActionList actions = ParseActions(input);
	std::unordered_set<McState> uniqueStates = {};
	SearchStates(actions, 0, 3, uniqueStates);

	McState t = 0;
	for (McState s : uniqueStates)
	{
		t += s;
	}

	return std::format("{}", t);
}

std::string Day5Solver::SolvePart2(const std::string& input)
{
	InitState();

	ActionList actions = ParseActions(input);
	std::unordered_set<McState> uniqueStates = {};
	FindAll(actions, uniqueStates);

	McState t = 0;
	for (McState s : uniqueStates)
	{
		t += s;
	}

	return std::format("{}", t);
}

void Day5Solver::InitState()
{

}