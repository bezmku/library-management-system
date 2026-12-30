#include "library_management/services/circulation_service.h"

#include <new>

namespace library_management {

namespace {

const char kReservationSeparator = '|';
const long long kSecondsPerDay = 86400;

// IDs are non-empty and cannot contain the reservation separator, so a
// reservation entry can always be split back into its book and member.
bool isValidId(const std::string &id) {
  return !id.empty() && id.find(kReservationSeparator) == std::string::npos;
}

std::string makeReservationEntry(const std::string &bookId,
                                 const std::string &memberId) {
  return bookId + kReservationSeparator + memberId;
}

bool entryMatchesBook(const std::string &entry, const std::string &bookId) {
  const std::string::size_type n = bookId.size();
  return entry.size() > n && entry.compare(0, n, bookId) == 0 &&
         entry[n] == kReservationSeparator;
}

std::string memberOfEntry(const std::string &entry, const std::string &bookId) {
  return entry.substr(bookId.size() + 1);
}

// O(r): removes the first entry equal to target and keeps the rest in order.
bool removeReservation(LinkedQueue &queue, const std::string &target) {
  bool removed = false;
  const int count = queue.size();
  for (int i = 0; i < count; ++i) {
    std::string entry;
    if (!queue.dequeue(entry)) {
      break;
    }
    if (!removed && entry == target) {
      removed = true;
    } else {
      queue.enqueue(entry);
    }
  }
  return removed;
}

// O(r): takes the earliest reservation for bookId and returns its member.
bool takeFirstReservationFor(LinkedQueue &queue, const std::string &bookId,
                             std::string &memberId) {
  bool taken = false;
  const int count = queue.size();
  for (int i = 0; i < count; ++i) {
    std::string entry;
    if (!queue.dequeue(entry)) {
      break;
    }
    if (!taken && entryMatchesBook(entry, bookId)) {
      memberId = memberOfEntry(entry, bookId);
      taken = true;
    } else {
      queue.enqueue(entry);
    }
  }
  return taken;
}

bool hasReservation(LinkedQueue &queue, const std::string &entryText) {
  bool found = false;
  const int count = queue.size();
  for (int i = 0; i < count; ++i) {
    std::string entry;
    if (!queue.dequeue(entry)) {
      break;
    }
    if (entry == entryText) {
      found = true;
    }
    queue.enqueue(entry);
  }
  return found;
}

} // namespace

CirculationService::CirculationService(BookRepository &books,
                                       MemberRepository &members,
                                       LoanRepository &loans)
    : books(books), members(members), loans(loans), reservations() {}

// O(b + m + l): checks the member, book and loan ID, then checks out a copy.
// The book is updated before the loan is stored; if the loan cannot be
// stored, the copy is returned again so counts stay consistent.
OperationStatus CirculationService::borrowBook(const std::string &loanId,
                                               const std::string &bookId,
                                               const std::string &memberId,
                                               std::time_t borrowedAt,
                                               std::time_t dueAt) {
  if (!isValidId(loanId) || !isValidId(bookId) || !isValidId(memberId) ||
      dueAt <= borrowedAt) {
    return OperationStatus::invalidInput;
  }

  Member member;
  if (!members.findById(memberId, member)) {
    return OperationStatus::notFound;
  }

  Book book;
  if (!books.findById(bookId, book)) {
    return OperationStatus::notFound;
  }

  Loan existing;
  if (loans.findById(loanId, existing)) {
    return OperationStatus::alreadyExists;
  }

  if (!book.checkoutCopy()) {
    return OperationStatus::unavailable;
  }
  if (books.update(book) != OperationStatus::success) {
    return OperationStatus::storageError;
  }

  const Loan loan(loanId, bookId, memberId, borrowedAt, dueAt);
  const OperationStatus added = loans.add(loan);
  if (added != OperationStatus::success) {
    book.returnCopy();
    books.update(book);
    return added;
  }
  return OperationStatus::success;
}

// O(b + l). Marks the loan returned, then puts the copy back on the shelf.
// A return date earlier than the borrowing date is rejected before any change.
OperationStatus CirculationService::returnBook(const std::string &loanId,
                                               std::time_t returnedAt) {
  if (!isValidId(loanId)) {
    return OperationStatus::invalidInput;
  }

  Loan loan;
  if (!loans.findById(loanId, loan)) {
    return OperationStatus::notFound;
  }
  if (loan.isReturned()) {
    return OperationStatus::alreadyReturned;
  }
  if (!loan.markReturned(returnedAt)) {
    return OperationStatus::invalidInput;
  }

  Book book;
  if (!books.findById(loan.getBookId(), book)) {
    return OperationStatus::storageError;
  }
  if (!book.returnCopy()) {
    return OperationStatus::storageError;
  }
  if (books.update(book) != OperationStatus::success) {
    return OperationStatus::storageError;
  }

  const OperationStatus updated = loans.update(loan);
  if (updated != OperationStatus::success) {
    book.checkoutCopy();
    books.update(book);
    return updated;
  }
  return OperationStatus::success;
}

// O(r) where r is the number of pending reservations. A member may hold only
// one reservation per book.
OperationStatus CirculationService::reserveBook(const std::string &bookId,
                                                const std::string &memberId) {
  if (!isValidId(bookId) || !isValidId(memberId)) {
    return OperationStatus::invalidInput;
  }

  Book book;
  if (!books.findById(bookId, book)) {
    return OperationStatus::notFound;
  }
  Member member;
  if (!members.findById(memberId, member)) {
    return OperationStatus::notFound;
  }

  const std::string entry = makeReservationEntry(bookId, memberId);
  if (hasReservation(reservations, entry)) {
    return OperationStatus::alreadyExists;
  }
  reservations.enqueue(entry);
  return OperationStatus::success;
}

// O(r).
OperationStatus CirculationService::cancelReservation(const std::string &bookId,
                                                      const std::string &memberId) {
  if (!isValidId(bookId) || !isValidId(memberId)) {
    return OperationStatus::invalidInput;
  }
  if (!removeReservation(reservations, makeReservationEntry(bookId, memberId))) {
    return OperationStatus::reservationNotFound;
  }
  return OperationStatus::success;
}

// O(r + b). Only serves a reservation when a copy is on the shelf for it, so
// the member is never told about a book they cannot take yet.
OperationStatus CirculationService::serveNextReservation(const std::string &bookId,
                                                         std::string &memberId) {
  if (!isValidId(bookId)) {
    return OperationStatus::invalidInput;
  }

  Book book;
  if (!books.findById(bookId, book)) {
    return OperationStatus::notFound;
  }
  if (!book.isAvailable()) {
    return OperationStatus::unavailable;
  }

  std::string next;
  if (!takeFirstReservationFor(reservations, bookId, next)) {
    return OperationStatus::reservationNotFound;
  }
  memberId = next;
  return OperationStatus::success;
}

// O(r). Writes member IDs in FIFO order. Returns false when some were left out.
bool CirculationService::copyReservations(const std::string &bookId,
                                          std::string *output, int capacity,
                                          int &copied) const {
  copied = 0;
  if (!isValidId(bookId) || capacity < 0 || (capacity > 0 && output == nullptr)) {
    return false;
  }

  bool fits = true;
  const int count = reservations.size();
  for (int i = 0; i < count; ++i) {
    std::string entry;
    if (!reservations.dequeue(entry)) {
      break;
    }
    if (entryMatchesBook(entry, bookId)) {
      if (copied < capacity) {
        output[copied] = memberOfEntry(entry, bookId);
        ++copied;
      } else {
        fits = false;
      }
    }
    reservations.enqueue(entry);
  }
  return fits;
}

// O(l) via the loan repository's member index scan.
bool CirculationService::copyMemberHistory(const std::string &memberId,
                                           Loan *output, int capacity,
                                           int &copied) const {
  return loans.copyByMemberId(memberId, output, capacity, copied);
}

// O(l): loads every loan once, then keeps the overdue ones in repository order.
bool CirculationService::copyOverdueLoans(std::time_t asOf, Loan *output,
                                          int capacity, int &copied) const {
  copied = 0;
  if (capacity < 0 || (capacity > 0 && output == nullptr)) {
    return false;
  }

  const int total = loans.size();
  if (total == 0) {
    return true;
  }

  Loan *all = new (std::nothrow) Loan[total];
  if (all == nullptr) {
    return false;
  }

  int loaded = 0;
  bool fits = loans.copyAll(all, total, loaded);
  for (int i = 0; i < loaded; ++i) {
    if (!all[i].isOverdue(asOf)) {
      continue;
    }
    if (copied < capacity) {
      output[copied] = all[i];
      ++copied;
    } else {
      fits = false;
    }
  }

  delete[] all;
  return fits;
}

// O(l). Whole days only: 1 day 23 hours late is charged as 1 day. A loan
// returned on or before its due time has no fine. Overdue loans that have
// not been returned are charged up to asOf.
bool CirculationService::calculateFine(const std::string &loanId,
                                       std::time_t asOf, double dailyRate,
                                       double &fine) const {
  fine = 0.0;
  if (!isValidId(loanId) || dailyRate < 0.0) {
    return false;
  }

  Loan loan;
  if (!loans.findById(loanId, loan)) {
    return false;
  }

  const std::time_t end = loan.isReturned() ? loan.getReturnedAt() : asOf;
  if (end <= loan.getDueAt()) {
    return true;
  }

  const long long overdueSeconds =
      static_cast<long long>(end - loan.getDueAt());
  const long long wholeDays = overdueSeconds / kSecondsPerDay;
  fine = static_cast<double>(wholeDays) * dailyRate;
  return true;
}

} // namespace library_management
