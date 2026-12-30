#include "library_management/data_structures/singly_linked_list.h"

#include <iostream>
#include <sstream>
#include <string>

using library_management::SinglyLinkedList;

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void testEmptyAndInvalidIndexes() {
  SinglyLinkedList list;
  std::string value = "unchanged";
  expect(list.isEmpty() && list.size() == 0, "new list is empty");
  expect(!list.getAt(0, value), "get rejects empty list index");
  expect(value == "unchanged", "invalid get leaves output unchanged");
  expect(!list.removeAt(0), "remove rejects empty list index");
  expect(!list.insertAt(-1, "bad"), "insert rejects negative index");
  expect(!list.insertAt(1, "bad"), "insert rejects index beyond size");
  expect(list.size() == 0, "invalid operations preserve size");
}

void testInsertionSearchAndTraversal() {
  SinglyLinkedList list;
  expect(list.insertAt(0, "middle"), "insert into empty list");
  list.prepend("first");
  list.append("last");
  expect(list.insertAt(2, "second"), "insert in middle");
  expect(list.size() == 4, "size tracks all insertions");
  expect(list.contains("second") && !list.contains("missing"), "search finds only present values");

  const std::string expected[] = {"first", "middle", "second", "last"};
  for (int index = 0; index < 4; ++index) {
    std::string value;
    expect(list.getAt(index, value) && value == expected[index],
           "indexed traversal returns expected value");
  }
  std::ostringstream output;
  list.print(output);
  expect(output.str() == "first -> middle -> second -> last\n",
         "print uses list order and separators");
}

void testDeletionTailTransitionsAndReuse() {
  SinglyLinkedList list;
  list.append("first");
  list.append("middle");
  list.append("last");
  expect(list.removeAt(2), "remove tail");
  list.append("new-tail");
  expect(list.removeAt(0), "remove head");
  expect(list.removeAt(0), "remove remaining head");
  expect(list.size() == 1, "list retains final node");
  std::string value;
  expect(list.getAt(0, value) && value == "new-tail", "tail pointer survives removals");
  expect(list.removeAt(0) && list.isEmpty(), "remove final node resets list");
  list.append("after-empty");
  expect(list.getAt(0, value) && value == "after-empty", "list appends after empty transition");
  list.clear();
  list.clear();
  expect(list.isEmpty() && list.size() == 0, "clear is safe when repeated");
  list.prepend("reused");
  expect(list.size() == 1, "list is reusable after clear");
}

} // namespace

int main() {
  testEmptyAndInvalidIndexes();
  testInsertionSearchAndTraversal();
  testDeletionTailTransitionsAndReuse();
  if (failures != 0) {
    std::cerr << failures << " singly linked list test(s) failed\n";
    return 1;
  }
  std::cout << "All singly linked list tests passed\n";
  return 0;
}
