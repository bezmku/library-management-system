#ifndef LIBRARY_MANAGEMENT_PERSISTENCE_SERVICE_H
#define LIBRARY_MANAGEMENT_PERSISTENCE_SERVICE_H

#include "library_management/repositories/book_repository.h"
#include "library_management/repositories/loan_repository.h"
#include "library_management/repositories/member_repository.h"

#include <string>

namespace library_management {

class PersistenceService {
public:
  // Saves books, members, and loans to one file. Returns false for file or
  // serialization errors; the implementation must escape delimiters safely.
  bool save(const std::string &filePath, const BookRepository &books,
            const MemberRepository &members,
            const LoanRepository &loans) const;

  // Loads records into empty repositories. Returns false on invalid input or
  // file errors; callers should use fresh repositories for a load attempt.
  bool load(const std::string &filePath, BookRepository &books,
            MemberRepository &members, LoanRepository &loans) const;
};

} // namespace library_management

#endif