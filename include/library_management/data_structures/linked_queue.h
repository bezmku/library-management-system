#ifndef LIBRARY_MANAGEMENT_LINKED_QUEUE_H
#define LIBRARY_MANAGEMENT_LINKED_QUEUE_H

#include <string>

namespace library_management {

class LinkedQueue {
private:
  struct Node {
    std::string value;
    Node *next;

    explicit Node(const std::string &value);
  };

  Node *frontNode;
  Node *backNode;
  int queueSize;

  LinkedQueue(const LinkedQueue &) = delete;
  LinkedQueue &operator=(const LinkedQueue &) = delete;

public:
  LinkedQueue();
  ~LinkedQueue();

  // O(1) time and O(1) auxiliary space: adds a value at the back.
  void enqueue(const std::string &value);

  // O(1) time and O(1) auxiliary space: removes the front value; false if empty.
  bool dequeue(std::string &output);

  // O(1) time and O(1) auxiliary space: copies the front value without removing it.
  bool peek(std::string &output) const;

  // O(1): returns the number of queued values.
  int size() const;

  // O(1): checks whether the queue is empty.
  bool isEmpty() const;

  // O(n) time and O(1) auxiliary space: deletes every node and resets the queue.
  void clear();
};

} // namespace library_management

#endif