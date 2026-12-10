#include "AdventCode.h"
#include "gtest/gtest.h"

class AdventOfCodeTest : public ::testing::Test {
public:
  AdventOfCodeTest() = default;
  ~AdventOfCodeTest() override = default;
};

TEST(AdventOfCodeTest, WorkingTest) {
  std::cout << "AdventCode test" << std::endl;
}

TEST(AdventCode, ReadAndGetMultiplicationOfBestThree) {}
