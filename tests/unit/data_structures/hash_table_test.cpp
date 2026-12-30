#include "library_management/data_structures/hash_table.h"

#include <iostream>
#include <string>

using library_management::HashTable;

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void testEmptyAndInvalidKeys() {
  HashTable table(0);
  std::string value = "unchanged";

  expect(table.isEmpty(), "new table is empty");
  expect(table.size() == 0, "new table has zero entries");
  expect(!table.put("", "value"), "empty key insertion is rejected");
  expect(!table.get("", value), "empty key lookup is rejected");
  expect(!table.remove(""), "empty key removal is rejected");
  expect(value == "unchanged", "rejected lookup leaves output unchanged");
}

void testCollisionAndRemoval() {
  HashTable table(1);
  std::string value;

  expect(table.put("alpha", "one"), "insert alpha");
  expect(table.put("beta", "two"), "insert beta into the same bucket");
  expect(table.put("gamma", "three"), "insert gamma into the same bucket");
  expect(table.size() == 3, "colliding keys are counted independently");
  expect(table.get("alpha", value) && value == "one", "lookup head of chain");
  expect(table.get("beta", value) && value == "two", "lookup middle of chain");
  expect(table.get("gamma", value) && value == "three", "lookup tail of chain");

  expect(table.remove("beta"), "remove middle entry in collision chain");
  expect(!table.get("beta", value), "removed key is no longer available");
  expect(table.get("alpha", value) && value == "one", "other chain entries survive removal");
  expect(table.get("gamma", value) && value == "three", "chain remains searchable");
  expect(table.remove("alpha"), "remove chain head");
  expect(table.remove("gamma"), "remove final chain entry");
  expect(table.isEmpty(), "table empties after all removals");
  expect(!table.remove("missing"), "missing key removal reports false");
}

void testReplacementAndClearReuse() {
  HashTable table(3);
  std::string value;

  expect(table.put("key", "old"), "insert initial value");
  expect(table.put("key", "new"), "put replaces an existing value");
  expect(table.size() == 1, "replacement does not increase size");
  expect(table.get("key", value) && value == "new", "lookup returns replacement");
  expect(!table.get("absent", value), "missing lookup reports false");
  expect(value == "new", "missing lookup leaves output unchanged");

  table.clear();
  table.clear();
  expect(table.isEmpty(), "clear is safe when repeated");
  expect(!table.get("key", value), "clear removes entries");
  expect(table.put("again", "usable"), "table accepts entries after clear");
  expect(table.get("again", value) && value == "usable", "reused table lookup works");
}

void testManyEntriesAndDestructor() {
  {
    HashTable table(7);
    for (int index = 0; index < 2000; ++index) {
      const std::string key = "key-" + std::to_string(index);
      expect(table.put(key, std::to_string(index)), "insert many entries");
    }
    expect(table.size() == 2000, "many entries are counted");
    for (int index = 0; index < 2000; ++index) {
      const std::string key = "key-" + std::to_string(index);
      std::string value;
      expect(table.get(key, value) && value == std::to_string(index),
             "many entries remain accessible");
    }
  }
}

} // namespace

int main() {
  testEmptyAndInvalidKeys();
  testCollisionAndRemoval();
  testReplacementAndClearReuse();
  testManyEntriesAndDestructor();

  if (failures != 0) {
    std::cerr << failures << " hash table test(s) failed\n";
    return 1;
  }
  std::cout << "All hash table tests passed\n";
  return 0;
}
