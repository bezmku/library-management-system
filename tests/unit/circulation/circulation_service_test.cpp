// Unit tests for library_management::CirculationService.
// Uses fake Book/Member repositories so the catalog implementation is not
// needed, and the real InMemoryLoanRepository for loan storage.
// Standalone program: builds with any C++11 compiler, no test framework needed.

#include "library_management/repositories/in_memory_loan_repository.h"
#include "library_management/services/circulation_service.h"

#include <iostream>
#include <string>

namespace {

int failures = 0;

#define CHECK(condition)                                                       \
  do {                                                                         \
    if (!(condition)) {                                                        \
      std::cerr << __FILE__ << ":" << __LINE__ << ": CHECK failed: "          \
                << #condition << "\n";                                         \
      ++failures;                                                              \
    }                                                                          \
  } while (0)

using namespace library_management;

const int kMaxRecords = 32;
const std::time_t kDay = 86400;
const std::time_t kStart = 1000000;

// Fixed-size fake that keeps records in a plain array.
class FakeBookRepository : public BookRepository {
private:
  Book items[kMaxRecords];
  int count;

  int indexOf(const std::string &id) const {
    for (int i = 0; i < count; ++i) {
      if (items[i].getId() == id) {
        return i;
      }
    }
    return -1;
  }

public:
  FakeBookRepository() : count(0) {}

  OperationStatus add(const Book &book) override {
    if (book.getId().empty()) return OperationStatus::invalidInput;
    if (indexOf(book.getId()) >= 0) return OperationStatus::alreadyExists;
    if (count >= kMaxRecords) return OperationStatus::storageError;
    items[count++] = book;
    return OperationStatus::success;
  }
  OperationStatus update(const Book &book) override {
    const int index = indexOf(book.getId());
    if (index < 0) return OperationStatus::notFound;
    items[index] = book;
    return OperationStatus::success;
  }
  OperationStatus removeById(const std::string &id) override {
    const int index = indexOf(id);
    if (index < 0) return OperationStatus::notFound;
    items[index] = items[--count];
    return OperationStatus::success;
  }
  bool findById(const std::string &id, Book &output) const override {
    const int index = indexOf(id);
    if (index < 0) return false;
    output = items[index];
    return true;
  }
  bool findByIsbn(const std::string &, Book &) const override { return false; }
  bool copyAll(Book *output, int capacity, int &copied) const override {
    copied = 0;
    for (int i = 0; i < count && copied < capacity; ++i) {
      output[copied++] = items[i];
    }
    return count <= capacity;
  }
  int size() const override { return count; }
  void clear() override { count = 0; }
};

class FakeMemberRepository : public MemberRepository {
private:
  Member items[kMaxRecords];
  int count;

  int indexOf(const std::string &id) const {
    for (int i = 0; i < count; ++i) {
      if (items[i].getId() == id) {
        return i;
      }
    }
    return -1;
  }

public:
  FakeMemberRepository() : count(0) {}

  OperationStatus add(const Member &member) override {
    if (member.getId().empty()) return OperationStatus::invalidInput;
    if (indexOf(member.getId()) >= 0) return OperationStatus::alreadyExists;
    if (count >= kMaxRecords) return OperationStatus::storageError;
    items[count++] = member;
    return OperationStatus::success;
  }
  OperationStatus update(const Member &member) override {
    const int index = indexOf(member.getId());
    if (index < 0) return OperationStatus::notFound;
    items[index] = member;
    return OperationStatus::success;
  }
  OperationStatus removeById(const std::string &id) override {
    const int index = indexOf(id);
    if (index < 0) return OperationStatus::notFound;
    items[index] = items[--count];
    return OperationStatus::success;
  }
  bool findById(const std::string &id, Member &output) const override {
    const int index = indexOf(id);
    if (index < 0) return false;
    output = items[index];
    return true;
  }
  bool copyAll(Member *output, int capacity, int &copied) const override {
    copied = 0;
    for (int i = 0; i < count && copied < capacity; ++i) {
      output[copied++] = items[i];
    }
    return count <= capacity;
  }
  int size() const override { return count; }
  void clear() override { count = 0; }
};

// Shared fixture: two books (B1 with one copy, B2 with two), two members.
struct Fixture {
  FakeBookRepository books;
  FakeMemberRepository members;
  InMemoryLoanRepository loans;
  CirculationService service;

  Fixture() : service(books, members, loans) {
    books.add(Book("B1", "Title One", "Author A", "111", "Fiction", 1, 1));
    books.add(Book("B2", "Title Two", "Author B", "222", "Science", 2, 2));
    members.add(Member("M1", "Alice", "alice@example.com"));
    members.add(Member("M2", "Bob", "bob@example.com"));
    members.add(Member("M3", "Carol", "carol@example.com"));
  }
};

void testBorrowChecksOutCopyAndStoresLoan() {
  Fixture f;
  CHECK(f.service.borrowBook("L1", "B2", "M1", kStart, kStart + 14 * kDay) ==
        OperationStatus::success);

  Book book;
  CHECK(f.books.findById("B2", book));
  CHECK(book.getAvailableCopies() == 1);

  Loan loan;
  CHECK(f.loans.findById("L1", loan));
  CHECK(loan.getBookId() == "B2");
  CHECK(loan.getMemberId() == "M1");
  CHECK(!loan.isReturned());
}

void testBorrowRejectsBadInput() {
  Fixture f;
  CHECK(f.service.borrowBook("", "B1", "M1", kStart, kStart + kDay) ==
        OperationStatus::invalidInput);
  CHECK(f.service.borrowBook("L1", "", "M1", kStart, kStart + kDay) ==
        OperationStatus::invalidInput);
  CHECK(f.service.borrowBook("L1", "B1", "", kStart, kStart + kDay) ==
        OperationStatus::invalidInput);
  CHECK(f.service.borrowBook("L1", "B1", "M1", kStart, kStart) ==
        OperationStatus::invalidInput);
  CHECK(f.service.borrowBook("L1", "B1", "M1", kStart, kStart - kDay) ==
        OperationStatus::invalidInput);
  CHECK(f.loans.size() == 0);
}

void testBorrowReportsMissingMemberAndBook() {
  Fixture f;
  CHECK(f.service.borrowBook("L1", "B1", "NOPE", kStart, kStart + kDay) ==
        OperationStatus::notFound);
  CHECK(f.service.borrowBook("L1", "NOPE", "M1", kStart, kStart + kDay) ==
        OperationStatus::notFound);
  CHECK(f.loans.size() == 0);
}

void testBorrowUnavailableWhenNoCopyLeft() {
  Fixture f;
  CHECK(f.service.borrowBook("L1", "B1", "M1", kStart, kStart + kDay) ==
        OperationStatus::success);
  CHECK(f.service.borrowBook("L2", "B1", "M2", kStart, kStart + kDay) ==
        OperationStatus::unavailable);

  Book book;
  CHECK(f.books.findById("B1", book));
  CHECK(book.getAvailableCopies() == 0);
  Loan rejected;
  CHECK(!f.loans.findById("L2", rejected));
}

void testBorrowRejectsDuplicateLoanId() {
  Fixture f;
  CHECK(f.service.borrowBook("L1", "B2", "M1", kStart, kStart + kDay) ==
        OperationStatus::success);
  CHECK(f.service.borrowBook("L1", "B2", "M2", kStart, kStart + kDay) ==
        OperationStatus::alreadyExists);

  Book book;
  CHECK(f.books.findById("B2", book));
  CHECK(book.getAvailableCopies() == 1);
}

void testReturnRestoresCopyAndRecordsDate() {
  Fixture f;
  CHECK(f.service.borrowBook("L1", "B1", "M1", kStart, kStart + 14 * kDay) ==
        OperationStatus::success);
  CHECK(f.service.returnBook("L1", kStart + 3 * kDay) ==
        OperationStatus::success);

  Book book;
  CHECK(f.books.findById("B1", book));
  CHECK(book.getAvailableCopies() == 1);

  Loan loan;
  CHECK(f.loans.findById("L1", loan));
  CHECK(loan.isReturned());
  CHECK(loan.getReturnedAt() == kStart + 3 * kDay);
}

void testReturnRejectsUnknownAndAlreadyReturned() {
  Fixture f;
  CHECK(f.service.returnBook("NOPE", kStart) == OperationStatus::notFound);
  CHECK(f.service.returnBook("", kStart) == OperationStatus::invalidInput);

  CHECK(f.service.borrowBook("L1", "B2", "M1", kStart, kStart + kDay) ==
        OperationStatus::success);
  CHECK(f.service.returnBook("L1", kStart + kDay / 2) ==
        OperationStatus::success);
  CHECK(f.service.returnBook("L1", kStart + kDay) ==
        OperationStatus::alreadyReturned);

  Book book;
  CHECK(f.books.findById("B2", book));
  CHECK(book.getAvailableCopies() == 2);
}

void testReturnRejectsDateBeforeBorrowing() {
  Fixture f;
  CHECK(f.service.borrowBook("L1", "B1", "M1", kStart, kStart + kDay) ==
        OperationStatus::success);
  CHECK(f.service.returnBook("L1", kStart - 1) == OperationStatus::invalidInput);

  Loan loan;
  CHECK(f.loans.findById("L1", loan));
  CHECK(!loan.isReturned());
  Book book;
  CHECK(f.books.findById("B1", book));
  CHECK(book.getAvailableCopies() == 0);
}

void testReservationsAreServedInFifoOrder() {
  Fixture f;
  CHECK(f.service.reserveBook("B1", "M2") == OperationStatus::success);
  CHECK(f.service.reserveBook("B1", "M3") == OperationStatus::success);

  std::string next;
  // Served only once a copy is on the shelf.
  CHECK(f.service.borrowBook("L1", "B1", "M1", kStart, kStart + kDay) ==
        OperationStatus::success);
  CHECK(f.service.serveNextReservation("B1", next) ==
        OperationStatus::unavailable);
  CHECK(f.service.returnBook("L1", kStart + kDay / 2) ==
        OperationStatus::success);

  CHECK(f.service.serveNextReservation("B1", next) == OperationStatus::success);
  CHECK(next == "M2");
  CHECK(f.service.serveNextReservation("B1", next) == OperationStatus::success);
  CHECK(next == "M3");
  CHECK(f.service.serveNextReservation("B1", next) ==
        OperationStatus::reservationNotFound);
}

void testDuplicateReservationRejected() {
  Fixture f;
  CHECK(f.service.reserveBook("B1", "M2") == OperationStatus::success);
  CHECK(f.service.reserveBook("B1", "M2") == OperationStatus::alreadyExists);

  std::string ids[4];
  int copied = -1;
  CHECK(f.service.copyReservations("B1", ids, 4, copied));
  CHECK(copied == 1);
}

void testReserveRejectsUnknownBookOrMember() {
  Fixture f;
  CHECK(f.service.reserveBook("NOPE", "M1") == OperationStatus::notFound);
  CHECK(f.service.reserveBook("B1", "NOPE") == OperationStatus::notFound);
  CHECK(f.service.reserveBook("", "M1") == OperationStatus::invalidInput);
}

void testCancelReservationKeepsOtherOrder() {
  Fixture f;
  f.service.reserveBook("B1", "M1");
  f.service.reserveBook("B1", "M2");
  f.service.reserveBook("B1", "M3");

  CHECK(f.service.cancelReservation("B1", "M2") == OperationStatus::success);
  CHECK(f.service.cancelReservation("B1", "M2") ==
        OperationStatus::reservationNotFound);

  std::string ids[4];
  int copied = 0;
  CHECK(f.service.copyReservations("B1", ids, 4, copied));
  CHECK(copied == 2);
  CHECK(ids[0] == "M1");
  CHECK(ids[1] == "M3");
}

void testReservationsStayPerBook() {
  Fixture f;
  f.service.reserveBook("B1", "M1");
  f.service.reserveBook("B2", "M2");
  f.service.reserveBook("B1", "M3");

  std::string ids[4];
  int copied = 0;
  CHECK(f.service.copyReservations("B1", ids, 4, copied));
  CHECK(copied == 2);
  CHECK(ids[0] == "M1");
  CHECK(ids[1] == "M3");

  copied = 0;
  CHECK(f.service.copyReservations("B2", ids, 4, copied));
  CHECK(copied == 1);
  CHECK(ids[0] == "M2");
}

void testCopyReservationsReportsInsufficientCapacity() {
  Fixture f;
  f.service.reserveBook("B1", "M1");
  f.service.reserveBook("B1", "M2");

  std::string ids[1];
  int copied = 0;
  CHECK(!f.service.copyReservations("B1", ids, 1, copied));
  CHECK(copied == 1);
  CHECK(ids[0] == "M1");
}

void testMemberHistoryListsOnlyThatMembersLoans() {
  Fixture f;
  f.service.borrowBook("L1", "B1", "M1", kStart, kStart + kDay);
  f.service.borrowBook("L2", "B2", "M2", kStart, kStart + kDay);
  f.service.borrowBook("L3", "B2", "M1", kStart, kStart + kDay);

  Loan history[4];
  int copied = 0;
  CHECK(f.service.copyMemberHistory("M1", history, 4, copied));
  CHECK(copied == 2);
  CHECK(history[0].getId() == "L1");
  CHECK(history[1].getId() == "L3");

  copied = 0;
  CHECK(f.service.copyMemberHistory("M3", history, 4, copied));
  CHECK(copied == 0);
}

void testReturnedLoansStayInHistory() {
  Fixture f;
  f.service.borrowBook("L1", "B1", "M1", kStart, kStart + kDay);
  f.service.returnBook("L1", kStart + kDay / 2);

  Loan history[2];
  int copied = 0;
  CHECK(f.service.copyMemberHistory("M1", history, 2, copied));
  CHECK(copied == 1);
  CHECK(history[0].isReturned());
}

void testOverdueListsOnlyUnreturnedPastDue() {
  Fixture f;
  // L1 overdue and still out, L2 returned late, L3 not yet due.
  f.service.borrowBook("L1", "B2", "M1", kStart, kStart + kDay);
  f.service.borrowBook("L2", "B2", "M2", kStart, kStart + kDay);
  f.service.borrowBook("L3", "B1", "M3", kStart, kStart + 30 * kDay);
  f.service.returnBook("L2", kStart + 3 * kDay);

  const std::time_t asOf = kStart + 2 * kDay;
  Loan overdue[4];
  int copied = 0;
  CHECK(f.service.copyOverdueLoans(asOf, overdue, 4, copied));
  CHECK(copied == 1);
  CHECK(overdue[0].getId() == "L1");
}

void testFineUsesWholeOverdueDays() {
  Fixture f;
  f.service.borrowBook("L1", "B1", "M1", kStart, kStart + 5 * kDay);

  double fine = -1.0;
  // 2 days and 23 hours past due counts as 2 whole days.
  CHECK(f.service.calculateFine("L1", kStart + 5 * kDay + 2 * kDay +
                                          23 * 3600,
                                0.5, fine));
  CHECK(fine == 1.0);
}

void testFineIsZeroBeforeDueAndAtDueTime() {
  Fixture f;
  f.service.borrowBook("L1", "B1", "M1", kStart, kStart + 5 * kDay);

  double fine = -1.0;
  CHECK(f.service.calculateFine("L1", kStart + 4 * kDay, 0.5, fine));
  CHECK(fine == 0.0);
  CHECK(f.service.calculateFine("L1", kStart + 5 * kDay, 0.5, fine));
  CHECK(fine == 0.0);
}

void testFineStopsAtReturnDate() {
  Fixture f;
  f.service.borrowBook("L1", "B1", "M1", kStart, kStart + 5 * kDay);
  f.service.returnBook("L1", kStart + 7 * kDay);

  double fine = -1.0;
  // Returned 2 days late; later asOf dates must not add more fine.
  CHECK(f.service.calculateFine("L1", kStart + 100 * kDay, 1.0, fine));
  CHECK(fine == 2.0);
}

void testFineRejectsUnknownLoanAndNegativeRate() {
  Fixture f;
  f.service.borrowBook("L1", "B1", "M1", kStart, kStart + kDay);

  double fine = 99.0;
  CHECK(!f.service.calculateFine("NOPE", kStart, 1.0, fine));
  CHECK(fine == 0.0);
  CHECK(!f.service.calculateFine("L1", kStart + 10 * kDay, -1.0, fine));
  CHECK(fine == 0.0);
}

} // namespace

int main() {
  testBorrowChecksOutCopyAndStoresLoan();
  testBorrowRejectsBadInput();
  testBorrowReportsMissingMemberAndBook();
  testBorrowUnavailableWhenNoCopyLeft();
  testBorrowRejectsDuplicateLoanId();
  testReturnRestoresCopyAndRecordsDate();
  testReturnRejectsUnknownAndAlreadyReturned();
  testReturnRejectsDateBeforeBorrowing();
  testReservationsAreServedInFifoOrder();
  testDuplicateReservationRejected();
  testReserveRejectsUnknownBookOrMember();
  testCancelReservationKeepsOtherOrder();
  testReservationsStayPerBook();
  testCopyReservationsReportsInsufficientCapacity();
  testMemberHistoryListsOnlyThatMembersLoans();
  testReturnedLoansStayInHistory();
  testOverdueListsOnlyUnreturnedPastDue();
  testFineUsesWholeOverdueDays();
  testFineIsZeroBeforeDueAndAtDueTime();
  testFineStopsAtReturnDate();
  testFineRejectsUnknownLoanAndNegativeRate();

  if (failures == 0) {
    std::cout << "circulation_service_test: all checks passed\n";
    return 0;
  }
  std::cerr << "circulation_service_test: " << failures
            << " check(s) failed\n";
  return 1;
}
