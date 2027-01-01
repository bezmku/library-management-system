#include "library_management/services/catalog_service.h"

#include <new>

namespace library_management {
namespace {

bool validBook(const Book &book) {
  return !book.getId().empty() && !book.getTitle().empty() &&
         !book.getAuthor().empty() && !book.getIsbn().empty() &&
         !book.getCategory().empty() && book.getTotalCopies() >= 0 &&
         book.getAvailableCopies() >= 0 &&
         book.getAvailableCopies() <= book.getTotalCopies();
}

bool validMember(const Member &member) {
  return !member.getId().empty() && !member.getName().empty() &&
         !member.getContact().empty();
}

template <typename Matches>
bool findBooks(const BookRepository &books, const std::string &value,
               Book *output, int capacity, int &resultCount,
               Matches matches) {
  resultCount = 0;
  if (capacity < 0 || (capacity > 0 && output == 0)) {
    return false;
  }

  const int count = books.size();
  if (count < 0) {
    return false;
  }
  if (count == 0) {
    return true;
  }

  Book *all = new (std::nothrow) Book[count];
  if (all == 0) {
    return false;
  }
  int copied = 0;
  if (!books.copyAll(all, count, copied) || copied != count) {
    delete[] all;
    return false;
  }

  bool fits = true;
  for (int i = 0; i < copied; ++i) {
    if (!matches(all[i], value)) {
      continue;
    }
    if (resultCount == capacity) {
      fits = false;
      break;
    }
    output[resultCount++] = all[i];
  }

  delete[] all;
  return fits;
}

} // namespace

CatalogService::CatalogService(BookRepository &books, MemberRepository &members)
    : books(books), members(members) {}

OperationStatus CatalogService::addBook(const Book &book) {
  if (!validBook(book)) {
    return OperationStatus::invalidInput;
  }
  return books.add(book);
}

OperationStatus CatalogService::editBook(const Book &book) {
  if (!validBook(book)) {
    return OperationStatus::invalidInput;
  }
  return books.update(book);
}

OperationStatus CatalogService::removeBook(const std::string &bookId) {
  if (bookId.empty()) {
    return OperationStatus::invalidInput;
  }

  Book book;
  if (!books.findById(bookId, book)) {
    return OperationStatus::notFound;
  }
  if (book.getAvailableCopies() != book.getTotalCopies()) {
    return OperationStatus::unavailable;
  }
  return books.removeById(bookId);
}

bool CatalogService::findBookById(const std::string &bookId,
                                  Book &output) const {
  if (bookId.empty()) {
    return false;
  }
  Book found;
  if (!books.findById(bookId, found)) {
    return false;
  }
  output = found;
  return true;
}

bool CatalogService::findBookByIsbn(const std::string &isbn,
                                    Book &output) const {
  if (isbn.empty()) {
    return false;
  }
  Book found;
  if (!books.findByIsbn(isbn, found)) {
    return false;
  }
  output = found;
  return true;
}

bool CatalogService::findBooksByTitle(const std::string &title, Book *output,
                                      int capacity, int &resultCount) const {
  return findBooks(books, title, output, capacity, resultCount,
                   [](const Book &book, const std::string &value) {
                     return book.getTitle() == value;
                   });
}

bool CatalogService::findBooksByAuthor(const std::string &author,
                                       Book *output, int capacity,
                                       int &resultCount) const {
  return findBooks(books, author, output, capacity, resultCount,
                   [](const Book &book, const std::string &value) {
                     return book.getAuthor() == value;
                   });
}

bool CatalogService::findBooksByCategory(const std::string &category,
                                         Book *output, int capacity,
                                         int &resultCount) const {
  return findBooks(books, category, output, capacity, resultCount,
                   [](const Book &book, const std::string &value) {
                     return book.getCategory() == value;
                   });
}

OperationStatus CatalogService::addMember(const Member &member) {
  if (!validMember(member)) {
    return OperationStatus::invalidInput;
  }
  return members.add(member);
}

OperationStatus CatalogService::editMember(const Member &member) {
  if (!validMember(member)) {
    return OperationStatus::invalidInput;
  }
  return members.update(member);
}

OperationStatus CatalogService::removeMember(const std::string &memberId) {
  if (memberId.empty()) {
    return OperationStatus::invalidInput;
  }
  return members.removeById(memberId);
}

bool CatalogService::findMemberById(const std::string &memberId,
                                    Member &output) const {
  if (memberId.empty()) {
    return false;
  }
  Member found;
  if (!members.findById(memberId, found)) {
    return false;
  }
  output = found;
  return true;
}

} // namespace library_management