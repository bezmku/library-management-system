#include "library_management/repositories/book_repository.h"
#include "library_management/repositories/member_repository.h"
#include "library_management/services/catalog_service.h"

#include <iostream>
#include <string>

namespace {

int failures = 0;

void expect(bool condition, const char *message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    ++failures;
  }
}

library_management::Book makeBook(const std::string &id,
                                  const std::string &title,
                                  const std::string &author,
                                  const std::string &isbn,
                                  const std::string &category, int total,
                                  int available) {
  return library_management::Book(id, title, author, isbn, category, total,
                                  available);
}

void testBookCrudAndSearch() {
  using namespace library_management;

  InMemoryBookRepository books;
  InMemoryMemberRepository members;
  CatalogService catalog(books, members);

  expect(catalog.addBook(Book()) == OperationStatus::invalidInput,
         "empty book is rejected");
  expect(catalog.addBook(makeBook("B-1", "Dune", "Frank Herbert", "ISBN-1",
                                  "Science Fiction", 2, 2)) ==
             OperationStatus::success,
         "valid book is added");
  expect(catalog.addBook(makeBook("B-1", "Other", "Author", "ISBN-2",
                                  "Category", 1, 1)) ==
             OperationStatus::alreadyExists,
         "duplicate book ID is rejected");
  expect(catalog.addBook(makeBook("B-2", "Other", "Author", "ISBN-1",
                                  "Category", 1, 1)) ==
             OperationStatus::alreadyExists,
         "duplicate ISBN is rejected");
  expect(catalog.addBook(makeBook("B-3", "Dune", "Frank Herbert", "ISBN-3",
                                  "Science Fiction", 2, 1)) ==
             OperationStatus::success,
         "book sharing title and author is allowed");
  expect(catalog.addBook(makeBook("B-4", "Foundation", "Isaac Asimov",
                                  "ISBN-4", "Science Fiction", 1, 1)) ==
             OperationStatus::success,
         "another valid book is added");

  Book found;
  expect(catalog.findBookById("B-1", found) && found.getTitle() == "Dune",
         "book can be found by ID");
  expect(catalog.findBookByIsbn("ISBN-3", found) && found.getId() == "B-3",
         "book can be found by ISBN");
  expect(!catalog.findBookById("missing", found), "unknown ID is not found");
  expect(!catalog.findBookByIsbn("missing", found),
         "unknown ISBN is not found");

  Book matches[3];
  int resultCount = -1;
  expect(catalog.findBooksByTitle("Dune", matches, 3, resultCount),
         "title search succeeds with enough capacity");
  expect(resultCount == 2 && matches[0].getId() == "B-1" &&
             matches[1].getId() == "B-3",
         "title search returns every exact match");
  expect(catalog.findBooksByAuthor("Frank Herbert", matches, 3, resultCount) &&
             resultCount == 2,
         "author search returns every exact match");
  expect(catalog.findBooksByCategory("Science Fiction", matches, 3,
                                     resultCount) &&
             resultCount == 3,
         "category search returns every exact match");
  expect(catalog.findBooksByTitle("dune", matches, 3, resultCount) &&
             resultCount == 0,
         "text search is exact and case-sensitive");
  expect(catalog.findBooksByTitle("missing", nullptr, 0, resultCount) &&
             resultCount == 0,
         "empty result supports a zero-capacity output");
  expect(!catalog.findBooksByTitle("Dune", matches, 1, resultCount) &&
             resultCount == 1,
         "undersized result output reports failure and copied count");
  expect(!catalog.findBooksByTitle("Dune", nullptr, 1, resultCount) &&
             resultCount == 0,
         "null output with positive capacity is rejected");
  expect(!catalog.findBooksByTitle("Dune", matches, -1, resultCount) &&
             resultCount == 0,
         "negative capacity is rejected");

  expect(catalog.editBook(makeBook("B-1", "Dune Messiah", "Frank Herbert",
                                   "ISBN-1-UPDATED", "Science Fiction", 3,
                                   3)) == OperationStatus::success,
         "existing book can be edited");
  expect(!catalog.findBookByIsbn("ISBN-1", found),
         "edited ISBN replaces the old ISBN");
  expect(catalog.findBookByIsbn("ISBN-1-UPDATED", found) &&
             found.getTitle() == "Dune Messiah",
         "edited book is available using its new ISBN");
  expect(catalog.findBooksByTitle("Dune", matches, 3, resultCount) &&
             resultCount == 1 && matches[0].getId() == "B-3",
         "edited title no longer appears in the previous search");
  expect(catalog.findBooksByTitle("Dune Messiah", matches, 3, resultCount) &&
             resultCount == 1 && matches[0].getId() == "B-1",
         "edited title is searchable");

  expect(catalog.removeBook("") == OperationStatus::invalidInput,
         "empty book ID is rejected for removal");
  expect(catalog.removeBook("missing") == OperationStatus::notFound,
         "unknown book cannot be removed");
  expect(catalog.removeBook("B-3") == OperationStatus::unavailable,
         "book with checked-out copies cannot be removed");
  expect(catalog.editBook(makeBook("B-3", "Dune", "Frank Herbert", "ISBN-3",
                                   "Science Fiction", 2, 2)) ==
             OperationStatus::success,
         "book copy counts can be restored before removal");
  expect(catalog.removeBook("B-3") == OperationStatus::success,
         "fully available book can be removed");
  expect(!catalog.findBookById("B-3", found),
         "removed book is no longer found");
}

void testMemberCrud() {
  using namespace library_management;

  InMemoryBookRepository books;
  InMemoryMemberRepository members;
  CatalogService catalog(books, members);

  expect(catalog.addMember(Member()) == OperationStatus::invalidInput,
         "empty member is rejected");
  expect(catalog.addMember(Member("M-1", "Beza Mitiku", "beza@example.com")) ==
             OperationStatus::success,
         "valid member is added");
  expect(catalog.addMember(Member("M-1", "Duplicate", "other@example.com")) ==
             OperationStatus::alreadyExists,
         "duplicate member ID is rejected");

  Member found;
  expect(catalog.findMemberById("M-1", found) &&
             found.getName() == "Beza Mitiku",
         "member can be found by ID");
  expect(!catalog.findMemberById("missing", found),
         "unknown member ID is not found");
  expect(catalog.editMember(Member("M-1", "Beza M.", "beza@uni.example")) ==
             OperationStatus::success,
         "member details can be edited");
  expect(catalog.findMemberById("M-1", found) && found.getName() == "Beza M." &&
             found.getContact() == "beza@uni.example",
         "edited member details are returned");
  expect(catalog.editMember(Member("M-2", "Unknown", "unknown@example.com")) ==
             OperationStatus::notFound,
         "editing an unknown member reports not found");
  expect(catalog.removeMember("") == OperationStatus::invalidInput,
         "empty member ID is rejected for removal");
  expect(catalog.removeMember("missing") == OperationStatus::notFound,
         "unknown member cannot be removed");
  expect(catalog.removeMember("M-1") == OperationStatus::success,
         "existing member can be removed");
  expect(!catalog.findMemberById("M-1", found),
         "removed member is no longer found");
}

} // namespace

int main() {
  testBookCrudAndSearch();
  testMemberCrud();

  if (failures != 0) {
    std::cerr << failures << " catalog test(s) failed\n";
    return 1;
  }
  std::cout << "All catalog tests passed\n";
  return 0;
}