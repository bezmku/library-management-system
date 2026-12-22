#ifndef LIBRARY_MANAGEMENT_LINKED_STACK_H
#define LIBRARY_MANAGEMENT_LINKED_STACK_H

#include <string>

namespace library_management {

class LinkedStack {
private:
  struct Node {
    std::string value;
    Node *next;

    explicit Node(const std::string &value);
  };

  Node *topNode;
  int stackSize;

  LinkedStack(const LinkedStack &) = delete;
  LinkedStack &operator=(const LinkedStack &) = delete;

public:
  LinkedStack();
  ~LinkedStack();

  // O(1): adds a value to the top of the stack.
  void push(const std::string &value);

  // O(1): removes the top value and copies it to output; false if empty.
  bool pop(std::string &output);

  // O(1): copies the top value to output without removing it.
  bool peek(std::string &output) const;

  // O(1): returns the number of stored values.
  int size() const;

  // O(1): checks whether the stack is empty.
  bool isEmpty() const;

  // O(n): deletes all nodes.
  void clear();
};

} // namespace library_management

#endif