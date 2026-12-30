#include "library_management/domain/loan.h"

namespace library_management {

Loan::Loan()
    : id(), bookId(), memberId(), borrowedAt(0), dueAt(0), returnedAt(0),
      returned(false) {}

Loan::Loan(const std::string &id, const std::string &bookId,
           const std::string &memberId, std::time_t borrowedAt,
           std::time_t dueAt)
    : id(id), bookId(bookId), memberId(memberId), borrowedAt(borrowedAt),
      dueAt(dueAt), returnedAt(0), returned(false) {}

const std::string &Loan::getId() const { return id; }

const std::string &Loan::getBookId() const { return bookId; }

const std::string &Loan::getMemberId() const { return memberId; }

std::time_t Loan::getBorrowedAt() const { return borrowedAt; }

std::time_t Loan::getDueAt() const { return dueAt; }

std::time_t Loan::getReturnedAt() const { return returnedAt; }

bool Loan::isReturned() const { return returned; }

// O(1). A return on the borrowing instant is allowed; only earlier dates fail.
bool Loan::markReturned(std::time_t when) {
  if (returned || when < borrowedAt) {
    return false;
  }
  returnedAt = when;
  returned = true;
  return true;
}

// O(1). Being exactly at the due time is not yet overdue.
bool Loan::isOverdue(std::time_t asOf) const {
  return !returned && asOf > dueAt;
}

} // namespace library_management
