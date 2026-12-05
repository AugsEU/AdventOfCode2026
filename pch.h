#pragma once
// Include
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <format>
#include <deque>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <signal.h>

// Macros
#define ARRAY_LENGTH(x) (sizeof(x)/sizeof(x[0]))
#define AUG_LOG(fmt, ...) printf("AUG_LOG[%04x]: " fmt "\n", (unsigned)__LINE__, __VA_ARGS__)

#define AUG_ASSERT(cnd, fmt, ...) do {      \
	if (!(cnd))                             \
	{                                       \
		AUG_LOG("ERR! " fmt, __VA_ARGS__);  \
		__debugbreak();                     \
	}                                       \
 } while(false)