#include "library_management/data_structures/min_heap.h"

#include <iostream>
#include <string>
#include <type_traits>

using library_management::DueDateEntry;
using library_management::MinHeap;

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

bool before(const DueDateEntry &left, const DueDateEntry &right) {
  return left.dueAt < right.dueAt ||
         (left.dueAt == right.dueAt && left.loanId < right.loanId);
}

void testEmptyAndSingleEntry() {
  MinHeap heap(0);
  DueDateEntry output(999, "unchanged");
  expect(heap.isEmpty(), "new heap is empty");
  expect(heap.size() == 0, "new heap size is zero");
  expect(!heap.peek(output), "peek fails on empty heap");
  expect(output.dueAt == 999 && output.loanId == "unchanged",
         "empty peek leaves output unchanged");
  expect(!heap.pop(output), "pop fails on empty heap");
  expect(output.dueAt == 999 && output.loanId == "unchanged",
         "empty pop leaves output unchanged");

  expect(heap.push(DueDateEntry(-5, "negative")), "push single negative timestamp");
  expect(heap.peek(output) && output.dueAt == -5 && output.loanId == "negative",
         "peek returns single entry");
  expect(heap.pop(output) && output.dueAt == -5, "pop returns single entry");
  expect(heap.isEmpty(), "heap is empty after final pop");
}

void testOrderingGrowthAndTies() {
  MinHeap heap(1);
  const DueDateEntry input[] = {
      DueDateEntry(10, "z"), DueDateEntry(3, "b"), DueDateEntry(3, "a"),
      DueDateEntry(-2, "early"), DueDateEntry(10, "a"), DueDateEntry(3, "b")};
  for (int index = 0; index < 6; ++index) {
    expect(heap.push(input[index]), "push grows heap as needed");
  }
  expect(heap.size() == 6, "heap size reflects all pushes");
  DueDateEntry output;
  expect(heap.peek(output) && output.dueAt == -2 && output.loanId == "early",
         "peek returns minimum timestamp");

  DueDateEntry previous;
  bool hasPrevious = false;
  for (int index = 0; index < 6; ++index) {
    expect(heap.pop(output), "pop returns an entry");
    expect(!hasPrevious || !before(output, previous),
           "popped entries are in chronological and tie-break order");
    previous = output;
    hasPrevious = true;
  }
  expect(heap.isEmpty(), "heap drains completely");
}

void testDeterministicSortedPopAndClear() {
  MinHeap heap(2);
  DueDateEntry expected[] = {DueDateEntry(4, "d"), DueDateEntry(1, "b"),
                             DueDateEntry(1, "a"), DueDateEntry(4, "c"),
                             DueDateEntry(-1, "x")};
  for (int index = 0; index < 5; ++index) {
    expect(heap.push(expected[index]), "push deterministic entry");
  }
  DueDateEntry output;
  DueDateEntry previous;
  bool hasPrevious = false;
  while (heap.pop(output)) {
    expect(!hasPrevious || !before(output, previous), "pop order is chronological and tie-broken");
    previous = output;
    hasPrevious = true;
  }

  heap.push(DueDateEntry(1, "retained capacity"));
  heap.clear();
  heap.clear();
  expect(heap.size() == 0 && heap.isEmpty(), "clear empties heap repeatedly");
  expect(heap.push(DueDateEntry(0, "reused")), "heap accepts entries after clear");
}

void testCopyRestrictionAndDestruction() {
  static_assert(!std::is_copy_constructible<MinHeap>::value,
                "MinHeap must not allow unsafe shallow copies");
  static_assert(!std::is_copy_assignable<MinHeap>::value,
                "MinHeap must not allow unsafe shallow copy assignment");
  {
    MinHeap heap(4);
    for (int index = 0; index < 5000; ++index) {
      expect(heap.push(DueDateEntry(index % 17, std::to_string(index))),
             "insert many heap entries");
    }
    expect(heap.size() == 5000, "many entries trigger expected growth");
  }
}

} // namespace

int main() {
  testEmptyAndSingleEntry();
  testOrderingGrowthAndTies();
  testDeterministicSortedPopAndClear();
  testCopyRestrictionAndDestruction();
  if (failures != 0) {
    std::cerr << failures << " min heap test(s) failed\n";
    return 1;
  }
  std::cout << "All min heap tests passed\n";
  return 0;
}
