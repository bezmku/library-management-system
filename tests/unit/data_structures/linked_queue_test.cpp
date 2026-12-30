#include "library_management/data_structures/linked_queue.h"

#include <iostream>
#include <string>

using library_management::LinkedQueue;

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void testEmptyAndSingleTransitions() {
  LinkedQueue queue;
  std::string value = "unchanged";
  expect(queue.isEmpty() && queue.size() == 0, "new queue is empty");
  expect(!queue.peek(value), "peek fails on empty queue");
  expect(value == "unchanged", "empty peek leaves output unchanged");
  expect(!queue.dequeue(value), "dequeue fails on empty queue");
  expect(value == "unchanged", "empty dequeue leaves output unchanged");

  queue.enqueue("only");
  expect(queue.size() == 1 && !queue.isEmpty(), "enqueue transitions to one item");
  expect(queue.dequeue(value) && value == "only", "dequeue returns singleton");
  expect(queue.isEmpty(), "dequeue transitions back to empty");
  queue.enqueue("again");
  expect(queue.peek(value) && value == "again", "queue works after singleton transition");
}

void testFifoAndRepeatedOperations() {
  LinkedQueue queue;
  std::string value;
  for (int index = 0; index < 1000; ++index) {
    queue.enqueue(std::to_string(index));
  }
  expect(queue.size() == 1000, "queue tracks repeated enqueues");
  for (int index = 0; index < 1000; ++index) {
    expect(queue.dequeue(value) && value == std::to_string(index), "queue preserves FIFO order");
  }
  expect(queue.isEmpty(), "queue drains after repeated operations");
  expect(!queue.dequeue(value), "dequeue remains false after draining");
}

void testClearAndReuse() {
  LinkedQueue queue;
  queue.enqueue("a");
  queue.enqueue("b");
  queue.clear();
  queue.clear();
  expect(queue.isEmpty() && queue.size() == 0, "repeated clear resets queue");
  queue.enqueue("reused");
  std::string value;
  expect(queue.dequeue(value) && value == "reused", "queue is reusable after clear");
}

} // namespace

int main() {
  testEmptyAndSingleTransitions();
  testFifoAndRepeatedOperations();
  testClearAndReuse();
  if (failures != 0) {
    std::cerr << failures << " linked queue test(s) failed\n";
    return 1;
  }
  std::cout << "All linked queue tests passed\n";
  return 0;
}
