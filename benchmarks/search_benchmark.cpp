#include "library_management/data_structures/binary_search_tree.h"
#include "library_management/data_structures/hash_table.h"

#include <chrono>
#include <iomanip>
#include <iostream>
#include <string>

namespace {

std::string makeKey(int value) {
  std::string key = std::to_string(value);
  while (key.size() < 8) {
    key.insert(key.begin(), '0');
  }
  return key;
}

int permutedIndex(int index, int count) {
  return (index * 7919) % count;
}

volatile int resultSink = 0;

} // namespace

int main() {
  const int dataSizes[] = {1000, 5000, 10000};
  const int dataSizeCount = sizeof(dataSizes) / sizeof(dataSizes[0]);
  const int repetitions = 20000;

  std::cout << "Search benchmark (" << repetitions
            << " successful lookups per structure)\n";
  std::cout << std::left << std::setw(10) << "Entries" << std::setw(18)
            << "Linear (ms)" << std::setw(18) << "Hash (ms)"
            << "BST (ms)\n";

  for (int sizeIndex = 0; sizeIndex < dataSizeCount; ++sizeIndex) {
    const int count = dataSizes[sizeIndex];
    std::string *keys = new std::string[count];
    for (int index = 0; index < count; ++index) {
      keys[index] = makeKey(index);
    }

    library_management::HashTable hashTable(count);
    library_management::BinarySearchTree tree;
    for (int index = 0; index < count; ++index) {
      const std::string key = keys[permutedIndex(index, count)];
      hashTable.put(key, key);
      tree.insert(key, key);
    }

    const int targetIndex = count / 2;
    const std::string &target = keys[targetIndex];
    int checksum = 0;

    const std::chrono::steady_clock::time_point linearStart =
        std::chrono::steady_clock::now();
    for (int repeat = 0; repeat < repetitions; ++repeat) {
      for (int index = 0; index < count; ++index) {
        if (keys[index] == target) {
          checksum += index;
          break;
        }
      }
    }
    const std::chrono::steady_clock::time_point linearEnd =
        std::chrono::steady_clock::now();

    std::string value;
    const std::chrono::steady_clock::time_point hashStart =
        std::chrono::steady_clock::now();
    for (int repeat = 0; repeat < repetitions; ++repeat) {
      if (hashTable.get(target, value)) {
        checksum += static_cast<int>(value.size());
      }
    }
    const std::chrono::steady_clock::time_point hashEnd =
        std::chrono::steady_clock::now();

    const std::chrono::steady_clock::time_point treeStart =
        std::chrono::steady_clock::now();
    for (int repeat = 0; repeat < repetitions; ++repeat) {
      if (tree.contains(target, target)) {
        checksum += static_cast<int>(target.size());
      }
    }
    const std::chrono::steady_clock::time_point treeEnd =
        std::chrono::steady_clock::now();

    const double linearMilliseconds =
        std::chrono::duration<double, std::milli>(linearEnd - linearStart).count();
    const double hashMilliseconds =
        std::chrono::duration<double, std::milli>(hashEnd - hashStart).count();
    const double treeMilliseconds =
        std::chrono::duration<double, std::milli>(treeEnd - treeStart).count();
    resultSink += checksum;

    std::cout << std::left << std::setw(10) << count << std::setw(18)
              << std::fixed << std::setprecision(3) << linearMilliseconds
              << std::setw(18) << hashMilliseconds << treeMilliseconds << '\n';
    delete[] keys;
  }

  return resultSink == 0 ? 1 : 0;
}
