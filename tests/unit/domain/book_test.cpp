#include "library_management/domain/book.h"

#include <iostream>

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

void testDefaultAndAccessors() {
  library_management::Book book;
  expect(book.getId().empty(), "default ID is empty");
  expect(book.getTitle().empty(), "default title is empty");
  expect(book.getAuthor().empty(), "default author is empty");
  expect(book.getIsbn().empty(), "default ISBN is empty");
  expect(book.getCategory().empty(), "default category is empty");
  expect(book.getTotalCopies() == 0, "default total copies are zero");
  expect(book.getAvailableCopies() == 0, "default available copies are zero");
  expect(!book.isAvailable(), "default book is unavailable");

  library_management::Book populated("B-1", "Dune", "Frank Herbert",
                                     "ISBN-1", "Science Fiction", 3, 2);
  expect(populated.getId() == "B-1", "constructor stores ID");
  expect(populated.getTitle() == "Dune", "constructor stores title");
  expect(populated.getAuthor() == "Frank Herbert", "constructor stores author");
  expect(populated.getIsbn() == "ISBN-1", "constructor stores ISBN");
  expect(populated.getCategory() == "Science Fiction",
         "constructor stores category");
  expect(populated.getTotalCopies() == 3, "constructor stores total copies");
  expect(populated.getAvailableCopies() == 2,
         "constructor stores available copies");
  expect(populated.isAvailable(), "positive availability is reported");
}

void testCopyCountTransitions() {
  library_management::Book book("B-2", "Example", "Author", "ISBN-2",
                                "Category", 2, 1);
  expect(book.checkoutCopy(), "checkout succeeds with an available copy");
  expect(book.getAvailableCopies() == 0, "checkout decrements availability");
  expect(!book.isAvailable(), "no available copies reports unavailable");
  expect(!book.checkoutCopy(), "checkout fails when no copies are available");

  expect(book.returnCopy(), "return succeeds when a copy is checked out");
  expect(book.getAvailableCopies() == 1, "return increments availability");
  expect(book.setCopyCounts(4, 3), "valid copy counts can be set");
  expect(book.getTotalCopies() == 4 && book.getAvailableCopies() == 3,
         "valid count update changes both values");
  expect(!book.setCopyCounts(-1, 0), "negative total copies are rejected");
  expect(!book.setCopyCounts(2, -1), "negative available copies are rejected");
  expect(!book.setCopyCounts(2, 3), "availability above total is rejected");
  expect(book.getTotalCopies() == 4 && book.getAvailableCopies() == 3,
         "invalid count updates leave the book unchanged");
  expect(book.setCopyCounts(1, 1), "copy counts can be reduced consistently");
  expect(!book.returnCopy(), "return fails when every copy is already in");
}

} // namespace

int main() {
  testDefaultAndAccessors();
  testCopyCountTransitions();

  if (failures != 0) {
    std::cerr << failures << " book test(s) failed\n";
    return 1;
  }
  std::cout << "All book tests passed\n";
  return 0;
}