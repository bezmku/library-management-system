#include "library_management/data_structures/linked_stack.h"

namespace library_management {

LinkedStack::Node::Node(const std::string &value)
    : value(value), next(nullptr) {}

LinkedStack::LinkedStack()
    : topNode(nullptr), stackSize(0) {}

LinkedStack::~LinkedStack() { clear(); }

void LinkedStack::push(const std::string &value) {
  Node *newNode = new Node(value);
  newNode->next = topNode;
  topNode = newNode;
  ++stackSize;
}

bool LinkedStack::pop(std::string &output) {
  if (topNode == nullptr) {
    return false;
  }

  Node *nodeToDelete = topNode;
  output = nodeToDelete->value;
  topNode = topNode->next;
  delete nodeToDelete;
  --stackSize;
  return true;
}

bool LinkedStack::peek(std::string &output) const {
  if (topNode == nullptr) {
    return false;
  }
  output = topNode->value;
  return true;
}

int LinkedStack::size() const { return stackSize; }

bool LinkedStack::isEmpty() const { return topNode == nullptr; }

void LinkedStack::clear() {
  while (topNode != nullptr) {
    Node *nodeToDelete = topNode;
    topNode = topNode->next;
    delete nodeToDelete;
  }
  stackSize = 0;
}

} // namespace library_management
