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

  // O(1): adds a value at the back of the queue.
  void enqueue(const std::string &value);

  // O(1): removes the front value; returns false if the queue is empty.
  bool dequeue(std::string &output);

  // O(1): copies the front value to output without removing it.
  bool peek(std::string &output) const;

  // O(1): returns the number of queued values.
  int size() const;

  // O(1): checks whether the queue is empty.
  bool isEmpty() const;

  // O(n): deletes every node and resets the queue to empty.
  void clear();
};

} // namespace library_management

#endif