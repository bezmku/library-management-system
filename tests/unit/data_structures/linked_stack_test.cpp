#include "library_management/data_structures/linked_stack.h"

#include <iostream>
#include <type_traits>

using library_management::LinkedStack;

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void testEmptyStack() {
  LinkedStack stack;
  std::string value = "unchanged";

  expect(stack.isEmpty(), "new stack is empty");
  expect(stack.size() == 0, "new stack has size zero");
  expect(!stack.pop(value), "pop is false on an empty stack");
  expect(value == "unchanged", "pop leaves output unchanged when empty");
  expect(!stack.peek(value), "peek is false on an empty stack");
  expect(value == "unchanged", "peek leaves output unchanged when empty");

  stack.clear();
  expect(stack.isEmpty(), "clear keeps an empty stack empty");
  expect(stack.size() == 0, "clear resets an empty stack size to zero");
  expect(!stack.pop(value), "repeated pop remains false on an empty stack");
  expect(value == "unchanged", "repeated empty pop preserves output");
}

void testOneElementStack() {
  LinkedStack stack;
  std::string value;

  stack.push("only");
  expect(!stack.isEmpty(), "one-element stack is not empty");
  expect(stack.size() == 1, "one-element stack size is one");
  expect(stack.peek(value) && value == "only", "peek returns the only element");
  expect(stack.size() == 1, "peek preserves size for one-element stack");

  expect(stack.pop(value) && value == "only", "pop returns the only element");
  expect(stack.isEmpty(), "one-element stack is empty after pop");
  expect(stack.size() == 0, "size is zero after popping the only element");
}

void testLifoAndSize() {
  LinkedStack stack;
  std::string value;

  stack.push("first");
  expect(stack.size() == 1, "size is one after first push");
  stack.push("second");
  expect(stack.size() == 2, "size is two after second push");
  stack.push("third");
  expect(stack.size() == 3, "size is three after third push");

  expect(stack.peek(value) && value == "third", "peek exposes the newest element");
  expect(stack.size() == 3, "peek does not change multiple-element size");

  expect(stack.pop(value) && value == "third", "first pop follows LIFO order");
  expect(stack.size() == 2, "size is two after first pop");
  expect(stack.pop(value) && value == "second", "second pop follows LIFO order");
  expect(stack.size() == 1, "size is one after second pop");
  expect(stack.pop(value) && value == "first", "third pop follows LIFO order");
  expect(stack.size() == 0, "size is zero after all pops");
  expect(stack.isEmpty(), "multiple-element stack is empty after all pops");
}

void testClearAndReuse() {
  LinkedStack stack;
  std::string value;

  stack.push("alpha");
  stack.push("beta");
  stack.push("gamma");
  stack.clear();

  expect(stack.isEmpty(), "clear empties a non-empty stack");
  expect(stack.size() == 0, "clear resets a non-empty stack size");
  expect(!stack.pop(value), "pop is false after clear");
  expect(!stack.peek(value), "peek is false after clear");

  stack.push("reused-one");
  stack.push("reused-two");
  expect(stack.size() == 2, "stack is reusable after clear");
  expect(stack.peek(value) && value == "reused-two", "reused stack has correct top");
  expect(stack.pop(value) && value == "reused-two", "reused stack pops correctly");
  expect(stack.pop(value) && value == "reused-one", "reused stack drains correctly");
  expect(stack.isEmpty(), "reused stack becomes empty");

  stack.push("");
  expect(stack.peek(value) && value.empty(), "empty string is a valid stack value");
  expect(stack.pop(value) && value.empty(), "empty string can be popped");
  expect(stack.isEmpty(), "stack empties after popping empty string");
}

void testCopyingIsPrevented() {
  static_assert(!std::is_copy_constructible<LinkedStack>::value,
                "LinkedStack must not support unsafe shallow copy construction");
  static_assert(!std::is_copy_assignable<LinkedStack>::value,
                "LinkedStack must not support unsafe shallow copy assignment");
}

void testDestructorLifecycle() {
  {
    LinkedStack stack;
    for (int index = 0; index < 10000; ++index) {
      stack.push("destructor-node");
    }
    expect(stack.size() == 10000, "destructor lifecycle stack reaches expected size");
  }

  {
    LinkedStack stack;
    stack.push("a");
    stack.push("b");
    stack.clear();
    stack.push("c");
  }
}

} // namespace

int main() {
  testEmptyStack();
  testOneElementStack();
  testLifoAndSize();
  testClearAndReuse();
  testCopyingIsPrevented();
  testDestructorLifecycle();

  if (failures != 0) {
    std::cerr << failures << " linked stack test(s) failed\n";
    return 1;
  }

  std::cout << "All linked stack tests passed\n";
  return 0;
}
