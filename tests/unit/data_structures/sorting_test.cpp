#include "library_management/data_structures/sorting.h"

#include <algorithm>
#include <iostream>
#include <random>
#include <string>

using library_management::mergeSort;

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void expectSortedLikeReference(const std::string *input, int count) {
  std::string actual[256];
  std::string expected[256];
  for (int index = 0; index < count; ++index) {
    actual[index] = input[index];
    expected[index] = input[index];
  }
  std::sort(expected, expected + count);
  expect(mergeSort(actual, count), "mergeSort accepts valid array");
  for (int index = 0; index < count; ++index) {
    expect(actual[index] == expected[index], "mergeSort matches reference order");
  }
}

void testBoundaries() {
  std::string value = "single";
  expect(mergeSort(nullptr, 0), "null array with zero count is accepted");
  expect(mergeSort(nullptr, -3), "negative count performs no work");
  expect(!mergeSort(nullptr, 1), "null array with positive count is rejected");
  expect(mergeSort(&value, 1), "single-element array is accepted");
  expect(value == "single", "single element remains unchanged");
}

void testCommonOrdersAndDuplicates() {
  const std::string sorted[] = {"a", "b", "c", "d"};
  const std::string reversed[] = {"d", "c", "b", "a"};
  const std::string duplicates[] = {"z", "a", "z", "", "a", "m"};
  expect(mergeSort(nullptr, 0), "empty input accepts a null array");
  expectSortedLikeReference(sorted, 4);
  expectSortedLikeReference(reversed, 4);
  expectSortedLikeReference(duplicates, 6);
}

void testLargeDeterministicInput() {
  std::string actual[256];
  std::string expected[256];
  std::mt19937 generator(740217);
  for (int index = 0; index < 256; ++index) {
    const int value = static_cast<int>(generator() % 101) - 50;
    actual[index] = "value-" + std::to_string(value);
    expected[index] = actual[index];
  }
  std::sort(expected, expected + 256);
  expect(mergeSort(actual, 256), "mergeSort handles large deterministic input");
  for (int index = 0; index < 256; ++index) {
    expect(actual[index] == expected[index], "large output matches reference sort");
  }
}

} // namespace

int main() {
  testBoundaries();
  testCommonOrdersAndDuplicates();
  testLargeDeterministicInput();
  if (failures != 0) {
    std::cerr << failures << " sorting test(s) failed\n";
    return 1;
  }
  std::cout << "All sorting tests passed\n";
  return 0;
}
