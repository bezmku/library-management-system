#ifndef LIBRARY_MANAGEMENT_CATALOG_SERVICE_H
#define LIBRARY_MANAGEMENT_CATALOG_SERVICE_H

#include "library_management/common/operation_status.h"
#include "library_management/domain/book.h"
#include "library_management/domain/member.h"
#include "library_management/repositories/book_repository.h"
#include "library_management/repositories/member_repository.h"
#include <string>

namespace library_management {

class CatalogService {
private:
  BookRepository &books;
  MemberRepository &members;

public:
  CatalogService(BookRepository &books, MemberRepository &members);

  OperationStatus addBook(const Book &book);
  OperationStatus editBook(const Book &book);
  // A book with checked-out copies must not be removed.
  OperationStatus removeBook(const std::string &bookId);
  bool findBookById(const std::string &bookId, Book &output) const;
  bool findBookByIsbn(const std::string &isbn, Book &output) const;

  // Exact, case-sensitive matches. Returns false when output capacity is
  // insufficient; resultCount gives the number actually copied.
  bool findBooksByTitle(const std::string &title, Book *output, int capacity,
                        int &resultCount) const;
  bool findBooksByAuthor(const std::string &author, Book *output, int capacity,
                         int &resultCount) const;
  bool findBooksByCategory(const std::string &category, Book *output,
                           int capacity, int &resultCount) const;

  OperationStatus addMember(const Member &member);
  OperationStatus editMember(const Member &member);
  OperationStatus removeMember(const std::string &memberId);
  bool findMemberById(const std::string &memberId, Member &output) const;
};

} // namespace library_management

#endif
