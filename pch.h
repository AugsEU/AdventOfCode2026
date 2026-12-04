#pragma once
// Include
#include <string>
#include <vector>
#include <array>
#include <memory>
#include <format>

#include <map>
#include <unordered_map>

// Macros
#define ARRAY_LENGTH(x) (sizeof(x)/sizeof(x[0]))
#define AUG_LOG(fmt, ...) printf("AUG_LOG[%04x]: " fmt "\n", (unsigned)__LINE__, __VA_ARGS__)