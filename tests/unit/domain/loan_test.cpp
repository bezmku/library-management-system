// Unit tests for library_management::Loan (domain/loan.h).
// Standalone program: builds with any C++11 compiler, no test framework needed.

#include "library_management/domain/loan.h"

#include <iostream>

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

// Fixed reference instants so the tests do not depend on the wall clock.
const std::time_t kBorrowed = 1000000;
const std::time_t kDue = kBorrowed + 14 * 86400;

library_management::Loan makeLoan() {
  return library_management::Loan("L1", "B1", "M1", kBorrowed, kDue);
}

void testDefaultConstructorIsEmptyAndActive() {
  library_management::Loan loan;
  CHECK(loan.getId().empty());
  CHECK(loan.getBookId().empty());
  CHECK(loan.getMemberId().empty());
  CHECK(!loan.isReturned());
}

void testConstructorStoresFields() {
  const library_management::Loan loan = makeLoan();
  CHECK(loan.getId() == "L1");
  CHECK(loan.getBookId() == "B1");
  CHECK(loan.getMemberId() == "M1");
  CHECK(loan.getBorrowedAt() == kBorrowed);
  CHECK(loan.getDueAt() == kDue);
  CHECK(loan.getReturnedAt() == 0);
  CHECK(!loan.isReturned());
}

void testMarkReturnedRecordsDateOnce() {
  library_management::Loan loan = makeLoan();
  const std::time_t returnedAt = kBorrowed + 86400;
  CHECK(loan.markReturned(returnedAt));
  CHECK(loan.isReturned());
  CHECK(loan.getReturnedAt() == returnedAt);
  CHECK(!loan.markReturned(returnedAt + 60));
  CHECK(loan.getReturnedAt() == returnedAt);
}

void testMarkReturnedRejectsDateBeforeBorrowing() {
  library_management::Loan loan = makeLoan();
  CHECK(!loan.markReturned(kBorrowed - 1));
  CHECK(!loan.isReturned());
  CHECK(loan.getReturnedAt() == 0);
}

void testMarkReturnedAcceptsBorrowingInstant() {
  library_management::Loan loan = makeLoan();
  CHECK(loan.markReturned(kBorrowed));
  CHECK(loan.isReturned());
}

void testOverdueIsStrictlyAfterDueTime() {
  const library_management::Loan loan = makeLoan();
  CHECK(!loan.isOverdue(kDue - 1));
  CHECK(!loan.isOverdue(kDue));
  CHECK(loan.isOverdue(kDue + 1));
}

void testReturnedLoanIsNeverOverdue() {
  library_management::Loan loan = makeLoan();
  CHECK(loan.markReturned(kDue + 3600));
  CHECK(!loan.isOverdue(kDue + 7 * 86400));
}

} // namespace

int main() {
  testDefaultConstructorIsEmptyAndActive();
  testConstructorStoresFields();
  testMarkReturnedRecordsDateOnce();
  testMarkReturnedRejectsDateBeforeBorrowing();
  testMarkReturnedAcceptsBorrowingInstant();
  testOverdueIsStrictlyAfterDueTime();
  testReturnedLoanIsNeverOverdue();

  if (failures == 0) {
    std::cout << "loan_test: all checks passed\n";
    return 0;
  }
  std::cerr << "loan_test: " << failures << " check(s) failed\n";
  return 1;
}
