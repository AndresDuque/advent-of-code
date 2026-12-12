#include "AdventCode.h"

#include <iostream>

namespace advent_code {

StringMapAppearance readNumber(std::ifstream file) {

  if (!file) {
    std::cerr << "File does not exists" << std::endl;
    return {};
  }
  std::string line;
  StringMapAppearance data;
  while (std::getline(file, line)) {
    int number = std::stoi(line);
    if (!data.contains(number)) {
      data.insert({number, 1});
    } else {
      ++data[number];
    }
  }

  return data;
}

template <Frequency mode> int multOfThree(StringMapAppearance &dataMap) {
  if (dataMap.empty() || dataMap.size() < 3) {
    return 0;
  }

  int product = 1;
  for (auto i = 0; i < 3; i++) {
    auto number = dataMap.begin()->first;
    auto count = dataMap.begin()->second;
    for (auto [key, value] : dataMap) {
      bool better;
      if constexpr (mode == Frequency::Least) {
        better = count > value;
      }
      if constexpr (mode == Frequency::Most) {
        better = count < value;
      }
      if (better) {
        count = value;
        number = key;
      }
    }
    product *= number;
    dataMap.erase(number);
  }

  return product;
}

template int multOfThree<Frequency::Least>(StringMapAppearance &);
template int multOfThree<Frequency::Most>(StringMapAppearance &);

} // namespace advent_code
