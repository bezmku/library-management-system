#ifndef LIBRARY_MANAGEMENT_MIN_HEAP_H
#define LIBRARY_MANAGEMENT_MIN_HEAP_H

#include <ctime>
#include <string>

namespace library_management {

struct DueDateEntry {
  std::time_t dueAt;
  std::string loanId;

  DueDateEntry();
  DueDateEntry(std::time_t dueAt, const std::string &loanId);
};

// A min-heap ordered by dueAt, with loanId as a deterministic tie-breaker.
class MinHeap {
private:
  DueDateEntry *entries;
  int heapSize;
  int capacity;

  void siftUp(int index);
  void siftDown(int index);

  MinHeap(const MinHeap &) = delete;
  MinHeap &operator=(const MinHeap &) = delete;

public:
  // O(capacity) time and space: allocates the initial raw array; minimum is one.
  explicit MinHeap(int initialCapacity = 16);
  ~MinHeap();

  // O(log n) amortized, O(n) on growth; O(1) auxiliary space, O(n) on growth.
  bool push(const DueDateEntry &entry);

  // O(1) time and O(1) auxiliary space: copies the earliest entry.
  bool peek(DueDateEntry &output) const;

  // O(log n) time and O(1) auxiliary space: removes and copies the earliest.
  bool pop(DueDateEntry &output);

  // O(1): returns the number of entries.
  int size() const;

  // O(1): checks whether the heap is empty.
  bool isEmpty() const;

  // O(1) time and O(1) auxiliary space: empties while retaining capacity.
  void clear();
};

} // namespace library_management

#endif