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

  // O(1) time and O(1) auxiliary space: adds a value at the beginning.
  void prepend(const std::string &value);

  // O(1) time and O(1) auxiliary space: appends using the tail pointer.
  void append(const std::string &value);

  // O(n) time and O(1) auxiliary space: inserts at [0, size()]; invalid indexes fail.
  bool insertAt(int index, const std::string &value);

  // O(n) time and O(1) auxiliary space: removes an indexed value; invalid indexes fail.
  bool removeAt(int index);

  // O(n) time and O(1) auxiliary space: copies an indexed value; invalid indexes fail.
  bool getAt(int index, std::string &output) const;

  // O(n) time and O(1) auxiliary space: checks whether a value is present.
  bool contains(const std::string &value) const;

  // O(1): returns the number of nodes.
  int size() const;

  // O(1): checks whether the list has no nodes.
  bool isEmpty() const;

  // O(n) time and O(1) auxiliary space: prints all values in list order.
  void print(std::ostream &output) const;

  // O(n) time and O(1) auxiliary space: deletes every node and resets the list.
  void clear();
};

} // namespace library_management

#endif