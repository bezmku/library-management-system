#ifndef LIBRARY_MANAGEMENT_HASH_TABLE_H
#define LIBRARY_MANAGEMENT_HASH_TABLE_H

#include <string>

namespace library_management {

// Separate-chaining hash table for string keys and string values.
class HashTable {
private:
  struct Entry {
    std::string key;
    std::string value;
    Entry *next;

    Entry(const std::string &key, const std::string &value);
  };

  Entry **buckets;
  int bucketCount;
  int entryCount;

  unsigned long hashKey(const std::string &key) const;

  HashTable(const HashTable &) = delete;
  HashTable &operator=(const HashTable &) = delete;

public:
  // O(bucketCount) time and space: creates the requested bucket array;
  // non-positive capacities use the implementation's default capacity.
  explicit HashTable(int initialBucketCount = 101);
  ~HashTable();

  // Expected O(1), worst-case O(n) time; O(1) auxiliary space (new entry O(1)).
  bool put(const std::string &key, const std::string &value);

  // Expected O(1), worst-case O(n) time and O(1) auxiliary space.
  bool get(const std::string &key, std::string &output) const;

  // Expected O(1), worst-case O(n) time and O(1) auxiliary space.
  bool remove(const std::string &key);

  // O(1): returns the number of key/value pairs.
  int size() const;

  // O(1): checks whether the table is empty.
  bool isEmpty() const;

  // O(n + bucketCount) time and O(1) auxiliary space: clears all entries.
  void clear();
};

} // namespace library_management

#endif