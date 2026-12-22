#ifndef LIBRARY_MANAGEMENT_SINGLY_LINKED_LIST_H
#define LIBRARY_MANAGEMENT_SINGLY_LINKED_LIST_H

#include <iosfwd>
#include <string>

namespace library_management {

class SinglyLinkedList {
private:
  struct Node {
    std::string value;
    Node *next;

    explicit Node(const std::string &value);
  };

  Node *head;
  Node *tail;
  int listSize;

  SinglyLinkedList(const SinglyLinkedList &) = delete;
  SinglyLinkedList &operator=(const SinglyLinkedList &) = delete;

public:
  SinglyLinkedList();
  ~SinglyLinkedList();

  // O(1): adds a value at the beginning of the list.
  void prepend(const std::string &value);

  // O(1): adds a value at the end using the tail pointer.
  void append(const std::string &value);

  // O(n): inserts at an index from 0 through size(); invalid indexes return false.
  bool insertAt(int index, const std::string &value);

  // O(n): removes the value at an index; invalid indexes return false.
  bool removeAt(int index);

  // O(n): copies the value at an index to output; invalid indexes return false.
  bool getAt(int index, std::string &output) const;

  // O(n): checks whether a value is present.
  bool contains(const std::string &value) const;

  // O(1): returns the number of nodes.
  int size() const;

  // O(1): checks whether the list has no nodes.
  bool isEmpty() const;

  // O(n): prints all values in list order.
  void print(std::ostream &output) const;

  // O(n): deletes every node and resets the list to empty.
  void clear();
};

} // namespace library_management

#endif