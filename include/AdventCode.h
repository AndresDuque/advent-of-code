#pragma once

#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

namespace advent_code {

using StringMapAppearance = std::unordered_map<std::string, int>;

/**
 * @brief function to read file line by line.
 */
std::vector<std::string> readNumber(std::ifstream file);

namespace day1 {

/**
 * @brief function to return the sum of the most repeated elements
 */
int sumOfTopThree(StringMapAppearance dataMap);

} // namespace day1
} // namespace advent_code
