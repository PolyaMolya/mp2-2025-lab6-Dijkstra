#pragma once
#include <string>
#include<climits>

int safeInputInt(const std::string& prompt, int minVal = INT_MIN, int maxVal = INT_MAX);