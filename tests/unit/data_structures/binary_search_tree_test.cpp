#include "library_management/data_structures/binary_search_tree.h"

#include <iostream>
#include <string>
#include <type_traits>

using library_management::BinarySearchTree;

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void expectOrder(BinarySearchTree &tree, const std::string *expectedKeys,
                 const std::string *expectedValues, int expectedCount) {
  std::string keys[32];
  std::string values[32];
  int written = -1;
  expect(tree.copyInOrder(keys, values, 32, written), "copy in-order output");
  expect(written == expectedCount, "in-order output count matches size");
  for (int index = 0; index < expectedCount; ++index) {
    expect(keys[index] == expectedKeys[index], "keys are lexicographically ordered");
    expect(values[index] == expectedValues[index], "values follow key ordering");
  }
}

void testEmptyAndOutputBoundaries() {
  BinarySearchTree tree;
  std::string value = "unchanged";
  int written = 17;

  expect(tree.size() == 0, "new tree has size zero");
  expect(!tree.findFirst("missing", value), "find fails on empty tree");
  expect(value == "unchanged", "missing find leaves output unchanged");
  expect(!tree.remove("missing", "value"), "remove fails on empty tree");
  expect(!tree.copyInOrder(nullptr, nullptr, 0, written), "empty tree still rejects null arrays");
  expect(written == 0, "empty output writes zero entries");
  expect(!tree.copyInOrder(nullptr, nullptr, 1, written), "null output arrays are rejected");
  expect(written == 0, "invalid output resets written count");
  tree.clear();
}

void testInsertLookupAndOrdering() {
  BinarySearchTree tree;
  expect(tree.insert("b", "two"), "insert root");
  expect(tree.insert("a", "first"), "insert left child");
  expect(tree.insert("c", "third"), "insert right child");
  expect(tree.insert("b", "one"), "same key with different value is allowed");
  expect(!tree.insert("b", "one"), "duplicate pair is rejected");
  expect(tree.size() == 4, "duplicate pair does not affect size");
  expect(tree.contains("b", "two"), "contains finds exact pair");
  expect(!tree.contains("b", "missing"), "contains rejects absent pair");

  std::string value;
  expect(tree.findFirst("b", value) && value == "one",
         "findFirst returns the first value in key/value order");
  expect(!tree.findFirst("missing", value), "findFirst rejects missing key");

  const std::string keys[] = {"a", "b", "b", "c"};
  const std::string values[] = {"first", "one", "two", "third"};
  expectOrder(tree, keys, values, 4);
  std::string outputValues[4];
  int written = 0;
  expect(!tree.copyInOrder(nullptr, outputValues, 4, written), "null key array is rejected");
}

void testRemovalCases() {
  BinarySearchTree tree;
  tree.insert("d", "root");
  tree.insert("b", "left");
  tree.insert("f", "right");
  tree.insert("a", "leaf");
  tree.insert("c", "leaf");
  tree.insert("e", "leaf");
  tree.insert("g", "leaf");

  expect(tree.remove("a", "leaf"), "remove leaf node");
  expect(!tree.contains("a", "leaf"), "leaf is absent after removal");
  expect(tree.remove("b", "left"), "remove node with one remaining child");
  expect(tree.contains("c", "leaf"), "one-child deletion retains child");
  expect(tree.remove("f", "right"), "remove node with two children");
  expect(tree.contains("e", "leaf") && tree.contains("g", "leaf"),
         "two-child deletion retains both subtrees");
  expect(tree.remove("d", "root"), "remove root with two children");
  expect(tree.size() == 3, "size tracks removals");
  expect(!tree.remove("d", "root"), "removing missing pair returns false");

  const std::string keys[] = {"c", "e", "g"};
  const std::string values[] = {"leaf", "leaf", "leaf"};
  expectOrder(tree, keys, values, 3);
  expect(tree.remove("c", "leaf"), "remove root with one child");
  expect(tree.remove("e", "leaf"), "remove root with one child again");
  expect(tree.remove("g", "leaf"), "remove final root");
  expect(tree.size() == 0, "tree becomes empty after repeated root removal");
}

void testCapacityAndClearReuse() {
  BinarySearchTree tree;
  tree.insert("a", "one");
  tree.insert("b", "two");
  std::string keys[1];
  std::string values[1];
  int written = -1;
  expect(!tree.copyInOrder(keys, values, 1, written), "undersized arrays are rejected");
  expect(written == 0, "undersized output writes no entries");
  tree.clear();
  tree.clear();
  expect(tree.size() == 0, "repeated clear is safe");
  expect(tree.insert("reused", "value"), "tree accepts nodes after clear");
  expect(tree.size() == 1, "reused tree size is correct");
}

void testLargeDestructorAndCopyRestriction() {
  static_assert(!std::is_copy_constructible<BinarySearchTree>::value,
                "BST must not allow unsafe shallow copies");
  static_assert(!std::is_copy_assignable<BinarySearchTree>::value,
                "BST must not allow unsafe shallow copy assignment");
  {
    BinarySearchTree tree;
    for (int index = 0; index < 300; ++index) {
      expect(tree.insert("key-" + std::to_string(index), "value"),
             "insert larger tree entry");
    }
    expect(tree.size() == 300, "larger tree has expected size");
  }
  {
    BinarySearchTree tree;
    for (int index = 0; index < 2000; ++index) {
      std::string key = std::to_string(index);
      while (key.size() < 4) {
        key.insert(key.begin(), '0');
      }
      expect(tree.insert(key, "skewed"), "insert sorted keys into skewed tree");
    }
    std::string keys[2000];
    std::string values[2000];
    int written = 0;
    expect(tree.copyInOrder(keys, values, 2000, written),
           "copy in order from a deep skewed tree");
    expect(written == 2000 && keys[0] == "0000" && keys[1999] == "1999",
           "skewed traversal preserves complete sorted output");
    tree.clear();
    expect(tree.size() == 0, "iterative clear handles a deep skewed tree");
  }
}

} // namespace

int main() {
  testEmptyAndOutputBoundaries();
  testInsertLookupAndOrdering();
  testRemovalCases();
  testCapacityAndClearReuse();
  testLargeDestructorAndCopyRestriction();
  if (failures != 0) {
    std::cerr << failures << " binary search tree test(s) failed\n";
    return 1;
  }
  std::cout << "All binary search tree tests passed\n";
  return 0;
}
