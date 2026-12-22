#include "library_management/data_structures/singly_linked_list.h"

#include <ostream>

namespace library_management {

SinglyLinkedList::Node::Node(const std::string &value)
    : value(value), next(nullptr) {}

SinglyLinkedList::SinglyLinkedList()
    : head(nullptr), tail(nullptr), listSize(0) {}

SinglyLinkedList::~SinglyLinkedList() { clear(); }

void SinglyLinkedList::prepend(const std::string &value) {
  Node *newNode = new Node(value);
  newNode->next = head;
  head = newNode;
  if (tail == nullptr) {
    tail = newNode;
  }
  ++listSize;
}

void SinglyLinkedList::append(const std::string &value) {
  Node *newNode = new Node(value);
  if (tail == nullptr) {
    head = newNode;
    tail = newNode;
  } else {
    tail->next = newNode;
    tail = newNode;
  }
  ++listSize;
}

bool SinglyLinkedList::insertAt(int index, const std::string &value) {
  if (index < 0 || index > listSize) {
    return false;
  }
  if (index == 0) {
    prepend(value);
    return true;
  }
  if (index == listSize) {
    append(value);
    return true;
  }

  Node *previous = head;
  for (int current = 0; current < index - 1; ++current) {
    previous = previous->next;
  }

  Node *newNode = new Node(value);
  newNode->next = previous->next;
  previous->next = newNode;
  ++listSize;
  return true;
}

bool SinglyLinkedList::removeAt(int index) {
  if (index < 0 || index >= listSize) {
    return false;
  }

  Node *nodeToDelete = head;
  if (index == 0) {
    head = head->next;
    if (head == nullptr) {
      tail = nullptr;
    }
  } else {
    Node *previous = head;
    for (int current = 0; current < index - 1; ++current) {
      previous = previous->next;
    }
    nodeToDelete = previous->next;
    previous->next = nodeToDelete->next;
    if (nodeToDelete == tail) {
      tail = previous;
    }
  }

  delete nodeToDelete;
  --listSize;
  return true;
}

bool SinglyLinkedList::getAt(int index, std::string &output) const {
  if (index < 0 || index >= listSize) {
    return false;
  }

  const Node *current = head;
  for (int position = 0; position < index; ++position) {
    current = current->next;
  }
  output = current->value;
  return true;
}

bool SinglyLinkedList::contains(const std::string &value) const {
  const Node *current = head;
  while (current != nullptr) {
    if (current->value == value) {
      return true;
    }
    current = current->next;
  }
  return false;
}

int SinglyLinkedList::size() const { return listSize; }

bool SinglyLinkedList::isEmpty() const { return head == nullptr; }

void SinglyLinkedList::print(std::ostream &output) const {
  const Node *current = head;
  while (current != nullptr) {
    output << current->value;
    if (current->next != nullptr) {
      output << " -> ";
    }
    current = current->next;
  }
  output << '\n';
}

void SinglyLinkedList::clear() {
  while (head != nullptr) {
    Node *nodeToDelete = head;
    head = head->next;
    delete nodeToDelete;
  }
  tail = nullptr;
  listSize = 0;
}

} // namespace library_management
