#ifndef LIBRARY_MANAGEMENT_BINARY_SEARCH_TREE_H
#define LIBRARY_MANAGEMENT_BINARY_SEARCH_TREE_H

#include <string>

namespace library_management {

// Stores key/value pairs ordered lexicographically by key and then value.
class BinarySearchTree {
private:
  struct Node {
    std::string key;
    std::string value;
    Node *left;
    Node *right;

    Node(const std::string &key, const std::string &value);
  };

  Node *root;
  int nodeCount;

  BinarySearchTree(const BinarySearchTree &) = delete;
  BinarySearchTree &operator=(const BinarySearchTree &) = delete;

public:
  BinarySearchTree();
  ~BinarySearchTree();

  // Average O(log n), worst-case O(n): adds a unique key/value pair.
  bool insert(const std::string &key, const std::string &value);

  // Average O(log n), worst-case O(n): removes the exact key/value pair.
  bool remove(const std::string &key, const std::string &value);

  // Average O(log n), worst-case O(n): copies one value for the key.
  bool findFirst(const std::string &key, std::string &value) const;

  // Average O(log n), worst-case O(n): tests for an exact pair.
  bool contains(const std::string &key, const std::string &value) const;

  // O(n): copies entries in key/value order. Returns false if output arrays
  // are null or too small; written reports how many entries were copied.
  bool copyInOrder(std::string *keys, std::string *values, int capacity,
                   int &written) const;

  // O(1): returns the number of pairs.
  int size() const;

  // O(n): releases every node and resets the tree.
  void clear();
};

} // namespace library_management

#endif