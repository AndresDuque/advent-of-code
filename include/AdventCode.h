#pragma once

#include <fstream>
#include <unordered_map>

namespace advent_code {

enum class Frequency { Least, Most };
using StringMapAppearance = std::unordered_map<int, int>;

/**
 * @brief function to read file line by line.
 */
StringMapAppearance readNumber(std::ifstream file);

/**
 * @brief function to return the multiplication of the most repeated elements
 */
template <Frequency mode> int multOfThree(StringMapAppearance &dataMap);

} // namespace advent_code
