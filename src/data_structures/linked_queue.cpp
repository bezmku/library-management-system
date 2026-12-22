#include "../../include/library_management/data_structures/linked_queue.h"

namespace library_management {

LinkedQueue::Node::Node(const std::string &value)
    : value(value), next(nullptr) {}

LinkedQueue::LinkedQueue()
    : frontNode(nullptr), backNode(nullptr), queueSize(0) {}

LinkedQueue::~LinkedQueue() { clear(); }

void LinkedQueue::enqueue(const std::string &value) {
  Node *newNode = new Node(value);
  if (backNode == nullptr) {
    frontNode = newNode;
    backNode = newNode;
  } else {
    backNode->next = newNode;
    backNode = newNode;
  }
  ++queueSize;
}

bool LinkedQueue::dequeue(std::string &output) {
  if (frontNode == nullptr) {
    return false;
  }

  Node *nodeToDelete = frontNode;
  output = nodeToDelete->value;
  frontNode = frontNode->next;
  if (frontNode == nullptr) {
    backNode = nullptr;
  }
  delete nodeToDelete;
  --queueSize;
  return true;
}

bool LinkedQueue::peek(std::string &output) const {
  if (frontNode == nullptr) {
    return false;
  }
  output = frontNode->value;
  return true;
}

int LinkedQueue::size() const { return queueSize; }

bool LinkedQueue::isEmpty() const { return frontNode == nullptr; }

void LinkedQueue::clear() {
  while (frontNode != nullptr) {
    Node *nodeToDelete = frontNode;
    frontNode = frontNode->next;
    delete nodeToDelete;
  }
  backNode = nullptr;
  queueSize = 0;
}

} // namespace library_management
