#include "AdventCode.h"
#include "gtest/gtest.h"
#include <fstream>

class AdventOfCodeTest : public ::testing::Test {
public:
  AdventOfCodeTest() = default;
  ~AdventOfCodeTest() override = default;
};

TEST(AdventOfCodeTest, ReadDayOneData) {

  std::ifstream dataFile{ADVENT_DATA_FILE};
  ASSERT_TRUE(dataFile.is_open()) << "Cannot open " << ADVENT_DATA_FILE;

  auto myMap = advent_code::readNumber(std::move(dataFile));
  ASSERT_FALSE(myMap.empty());

  EXPECT_EQ(advent_code::multOfThree<advent_code::Frequency::Most>(myMap),
            64195560);
  EXPECT_EQ(advent_code::multOfThree<advent_code::Frequency::Least>(myMap),
            294123312);
}
