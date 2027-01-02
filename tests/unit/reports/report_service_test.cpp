// Unit tests for library_management::ReportService.
// Uses local fake repositories so it has no dependency on catalog,
// circulation, or UI implementations.

#include "library_management/services/report_service.h"

#include <climits>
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

using namespace library_management;

const int kMaxRecords = 64;
const std::time_t kDay = 86400;
const std::time_t kBase = 1700000000;

class FakeBookRepository : public BookRepository {
private:
  Book items[kMaxRecords];
  int count;
  bool failCopyAll;

  int indexOf(const std::string &id) const {
    for (int i = 0; i < count; ++i) {
      if (items[i].getId() == id) {
        return i;
      }
    }
    return -1;
  }

public:
  FakeBookRepository() : count(0), failCopyAll(false) {}

  void setFailCopyAll(bool fail) { failCopyAll = fail; }

  OperationStatus addRaw(const Book &book) {
    if (count >= kMaxRecords) {
      return OperationStatus::storageError;
    }
    items[count++] = book;
    return OperationStatus::success;
  }

  OperationStatus add(const Book &book) override {
    if (book.getId().empty() || book.getIsbn().empty()) {
      return OperationStatus::invalidInput;
    }
    if (indexOf(book.getId()) >= 0) {
      return OperationStatus::alreadyExists;
    }
    return addRaw(book);
  }

  OperationStatus update(const Book &book) override {
    const int index = indexOf(book.getId());
    if (index < 0) {
      return OperationStatus::notFound;
    }
    items[index] = book;
    return OperationStatus::success;
  }

  OperationStatus removeById(const std::string &id) override {
    const int index = indexOf(id);
    if (index < 0) {
      return OperationStatus::notFound;
    }
    for (int i = index + 1; i < count; ++i) {
      items[i - 1] = items[i];
    }
    --count;
    return OperationStatus::success;
  }

  bool findById(const std::string &id, Book &output) const override {
    const int index = indexOf(id);
    if (index < 0) {
      return false;
    }
    output = items[index];
    return true;
  }

  bool findByIsbn(const std::string &isbn, Book &output) const override {
    for (int i = 0; i < count; ++i) {
      if (items[i].getIsbn() == isbn) {
        output = items[i];
        return true;
      }
    }
    return false;
  }

  bool copyAll(Book *output, int capacity, int &copied) const override {
    copied = 0;
    if (failCopyAll || capacity < 0 || (capacity > 0 && output == nullptr)) {
      return false;
    }
    const int toCopy = count < capacity ? count : capacity;
    for (int i = 0; i < toCopy; ++i) {
      output[i] = items[i];
    }
    copied = toCopy;
    return toCopy == count;
  }

  int size() const override { return count; }
  void clear() override { count = 0; }
};

class FakeLoanRepository : public LoanRepository {
private:
  Loan items[kMaxRecords];
  int count;
  bool failCopyAll;

  int indexOf(const std::string &id) const {
    for (int i = 0; i < count; ++i) {
      if (items[i].getId() == id) {
        return i;
      }
    }
    return -1;
  }

public:
  FakeLoanRepository() : count(0), failCopyAll(false) {}

  void setFailCopyAll(bool fail) { failCopyAll = fail; }

  OperationStatus addRaw(const Loan &loan) {
    if (count >= kMaxRecords) {
      return OperationStatus::storageError;
    }
    items[count++] = loan;
    return OperationStatus::success;
  }

  OperationStatus add(const Loan &loan) override {
    if (loan.getId().empty()) {
      return OperationStatus::invalidInput;
    }
    if (indexOf(loan.getId()) >= 0) {
      return OperationStatus::alreadyExists;
    }
    return addRaw(loan);
  }

  OperationStatus update(const Loan &loan) override {
    const int index = indexOf(loan.getId());
    if (index < 0) {
      return OperationStatus::notFound;
    }
    items[index] = loan;
    return OperationStatus::success;
  }

  bool findById(const std::string &id, Loan &output) const override {
    const int index = indexOf(id);
    if (index < 0) {
      return false;
    }
    output = items[index];
    return true;
  }

  bool copyByMemberId(const std::string &memberId, Loan *output, int capacity,
                      int &copied) const override {
    copied = 0;
    if (capacity < 0 || (capacity > 0 && output == nullptr)) {
      return false;
    }
    bool fits = true;
    for (int i = 0; i < count; ++i) {
      if (items[i].getMemberId() != memberId) {
        continue;
      }
      if (copied < capacity) {
        output[copied++] = items[i];
      } else {
        fits = false;
      }
    }
    return fits;
  }

  bool copyAll(Loan *output, int capacity, int &copied) const override {
    copied = 0;
    if (failCopyAll || capacity < 0 || (capacity > 0 && output == nullptr)) {
      return false;
    }
    const int toCopy = count < capacity ? count : capacity;
    for (int i = 0; i < toCopy; ++i) {
      output[i] = items[i];
    }
    copied = toCopy;
    return toCopy == count;
  }

  int size() const override { return count; }
  void clear() override { count = 0; }
};

void testDefaultReportStructs() {
  InventoryReport inventory;
  expect(inventory.bookTitles == 0 && inventory.totalCopies == 0 &&
             inventory.availableCopies == 0 && inventory.checkedOutCopies == 0,
         "default InventoryReport initializes all counts to zero");

  PopularBookReport popular;
  expect(popular.book.getId().empty() && popular.checkoutCount == 0,
         "default PopularBookReport initializes empty book and zero count");
}

void testEmptyRepositories() {
  FakeBookRepository books;
  FakeLoanRepository loans;
  ReportService reports(books, loans);

  InventoryReport inventory;
  inventory.bookTitles = 99;
  expect(reports.getInventory(inventory), "empty inventory succeeds");
  expect(inventory.bookTitles == 0 && inventory.totalCopies == 0 &&
             inventory.availableCopies == 0 && inventory.checkedOutCopies == 0,
         "empty inventory reports all zeros");

  int copied = -1;
  expect(reports.copyMostPopularBooks(nullptr, 0, copied) && copied == 0,
         "empty popularity report supports zero capacity");
  expect(reports.copyOverdueLoans(kBase, nullptr, 0, copied) && copied == 0,
         "empty overdue report supports zero capacity");
}

void testInventoryAggregationAndErrors() {
  FakeBookRepository books;
  FakeLoanRepository loans;
  ReportService reports(books, loans);

  books.add(Book("B1", "Algorithms", "CLRS", "111", "CS", 5, 3));
  books.add(Book("B2", "Clean Code", "Martin", "222", "SE", 2, 0));
  books.add(Book("B3", "Reference", "Team", "333", "Docs", 0, 0));

  InventoryReport report;
  expect(reports.getInventory(report), "inventory succeeds for valid catalog");
  expect(report.bookTitles == 3, "inventory counts distinct titles");
  expect(report.totalCopies == 7, "inventory sums total copies");
  expect(report.availableCopies == 3, "inventory sums available copies");
  expect(report.checkedOutCopies == 4, "inventory derives checked-out copies");

  // Repository copyAll failure leaves output unchanged.
  books.setFailCopyAll(true);
  expect(!reports.getInventory(report),
         "inventory fails when repository copyAll fails");
  expect(report.bookTitles == 3 && report.totalCopies == 7,
         "failed inventory leaves output unchanged");
  books.setFailCopyAll(false);

  // Corrupted copy counts (available > total) are rejected.
  FakeBookRepository corruptBooks;
  corruptBooks.addRaw(Book("B-bad", "Bad", "Author", "999", "Misc", 1, 2));
  ReportService corruptReports(corruptBooks, loans);
  expect(!corruptReports.getInventory(report),
         "inventory rejects availableCopies > totalCopies");
  expect(report.bookTitles == 3, "invalid copy counts leave output unchanged");

  // Integer overflow is detected cleanly.
  FakeBookRepository overflowBooks;
  overflowBooks.addRaw(
      Book("B-o1", "Huge 1", "Author", "881", "Misc", INT_MAX, INT_MAX));
  overflowBooks.addRaw(Book("B-o2", "Huge 2", "Author", "882", "Misc", 1, 1));
  ReportService overflowReports(overflowBooks, loans);
  expect(!overflowReports.getInventory(report),
         "inventory rejects integer overflow in totals");
  expect(report.bookTitles == 3, "overflow leaves output unchanged");
}

void testMostPopularOrderingStabilityAndOrphans() {
  FakeBookRepository books;
  FakeLoanRepository loans;
  ReportService reports(books, loans);

  books.add(Book("B1", "Zebra", "A", "1", "C", 2, 2));
  books.add(Book("B2", "Dune", "Frank Herbert", "2", "SciFi", 2, 1));
  books.add(Book("B3", "Alpha", "B", "3", "C", 1, 0));
  books.add(Book("B4", "Dune", "Frank Herbert", "4", "SciFi", 1, 1));
  books.add(Book("B5", "Unused", "C", "5", "C", 1, 1));

  // B2: 2 loans (1 returned, 1 active)
  Loan l1("L1", "B2", "M1", kBase, kBase + 5 * kDay);
  expect(l1.markReturned(kBase + 2 * kDay), "mark L1 returned");
  loans.add(l1);
  loans.add(Loan("L2", "B2", "M2", kBase, kBase + 5 * kDay));

  // B4: 2 loans (active) -> ties B2 in count and title; B2 must stay before B4
  loans.add(Loan("L3", "B4", "M1", kBase, kBase + 5 * kDay));
  loans.add(Loan("L4", "B4", "M3", kBase, kBase + 5 * kDay));

  // B3: 1 loan, B1: 1 loan -> Alpha before Zebra
  loans.add(Loan("L5", "B3", "M1", kBase, kBase + 5 * kDay));
  loans.add(Loan("L6", "B1", "M2", kBase, kBase + 5 * kDay));

  // Orphaned loan for a book removed from catalog -> ignored
  loans.add(Loan("L7", "REMOVED-BOOK", "M1", kBase, kBase + 5 * kDay));

  PopularBookReport results[5];
  int copied = 0;
  expect(reports.copyMostPopularBooks(results, 5, copied),
         "popular books succeeds with exact capacity");
  expect(copied == 5, "all catalog books are returned including 0-checkout");
  expect(results[0].book.getId() == "B2" && results[0].checkoutCount == 2,
         "first tie entry preserves repository order (B2)");
  expect(results[1].book.getId() == "B4" && results[1].checkoutCount == 2,
         "second tie entry preserves repository order (B4)");
  expect(results[2].book.getId() == "B3" && results[2].checkoutCount == 1,
         "equal checkout counts sort by title ascending (Alpha)");
  expect(results[3].book.getId() == "B1" && results[3].checkoutCount == 1,
         "equal checkout counts sort by title ascending (Zebra)");
  expect(results[4].book.getId() == "B5" && results[4].checkoutCount == 0,
         "zero-checkout book ranks last");

  // Capacity and argument checks.
  PopularBookReport partial[2];
  expect(!reports.copyMostPopularBooks(partial, 2, copied) && copied == 2,
         "undersized capacity reports false and writes top entries");
  expect(partial[0].book.getId() == "B2" && partial[1].book.getId() == "B4",
         "partial output contains highest-ranked books");
  expect(!reports.copyMostPopularBooks(nullptr, 0, copied) && copied == 0,
         "zero capacity fails when catalog is non-empty");
  expect(!reports.copyMostPopularBooks(nullptr, 1, copied) && copied == 0,
         "null output with positive capacity fails");
  expect(!reports.copyMostPopularBooks(partial, -1, copied) && copied == 0,
         "negative capacity fails");

  // Repository failure check.
  loans.setFailCopyAll(true);
  expect(!reports.copyMostPopularBooks(results, 5, copied) && copied == 0,
         "popular books fails when loan copyAll fails");
  loans.setFailCopyAll(false);
}

void testOverdueOrderingBoundariesAndErrors() {
  FakeBookRepository books;
  FakeLoanRepository loans;
  ReportService reports(books, loans);

  const std::time_t asOf = kBase + 10 * kDay;
  // Returned late -> NOT overdue.
  Loan returnedLate("L-RET", "B1", "M1", kBase, kBase + 2 * kDay);
  expect(returnedLate.markReturned(kBase + 12 * kDay), "mark late return");
  loans.add(returnedLate);

  // Due exactly at asOf -> NOT overdue.
  loans.add(Loan("L-EXACT", "B1", "M1", kBase, asOf));

  // Future due date -> NOT overdue.
  loans.add(Loan("L-FUTURE", "B1", "M1", kBase, asOf + kDay));

  // Overdue loans inserted out of order, including a dueAt tie.
  loans.add(Loan("L-5", "B1", "M1", kBase, kBase + 5 * kDay));
  loans.add(Loan("L-2B", "B1", "M2", kBase, kBase + 2 * kDay));
  loans.add(Loan("L-2A", "B1", "M3", kBase, kBase + 2 * kDay));
  loans.add(Loan("L-8", "B1", "M4", kBase, kBase + 8 * kDay));

  // When no loans are overdue at an early timestamp, nullptr/0 succeeds.
  int copied = -1;
  expect(reports.copyOverdueLoans(kBase + kDay, nullptr, 0, copied) &&
             copied == 0,
         "no overdue loans supports zero capacity");

  Loan overdue[4];
  expect(reports.copyOverdueLoans(asOf, overdue, 4, copied) && copied == 4,
         "all overdue loans are returned");
  expect(overdue[0].getId() == "L-2A" && overdue[1].getId() == "L-2B" &&
             overdue[2].getId() == "L-5" && overdue[3].getId() == "L-8",
         "overdue loans are ordered by earliest dueAt then loanId ascending");

  Loan partial[2];
  expect(!reports.copyOverdueLoans(asOf, partial, 2, copied) && copied == 2,
         "undersized overdue capacity returns false with written count");
  expect(partial[0].getId() == "L-2A" && partial[1].getId() == "L-2B",
         "partial overdue output contains most overdue loans");

  expect(!reports.copyOverdueLoans(asOf, nullptr, 0, copied) && copied == 0,
         "zero capacity fails when overdue loans exist");
  expect(!reports.copyOverdueLoans(asOf, nullptr, 1, copied) && copied == 0,
         "null output with positive capacity fails");
  expect(!reports.copyOverdueLoans(asOf, partial, -1, copied) && copied == 0,
         "negative capacity fails");

  // Repository copyAll failure.
  loans.setFailCopyAll(true);
  expect(!reports.copyOverdueLoans(asOf, overdue, 4, copied) && copied == 0,
         "overdue report fails when loan copyAll fails");
  loans.setFailCopyAll(false);

  // Malformed empty loan ID or duplicate loan ID in a fake repo fails safely.
  FakeLoanRepository badLoans;
  badLoans.addRaw(Loan("", "B1", "M1", kBase, kBase + kDay));
  ReportService badReports(books, badLoans);
  expect(!badReports.copyOverdueLoans(asOf, overdue, 4, copied) && copied == 0,
         "overdue report rejects empty overdue loan ID");

  FakeLoanRepository dupLoans;
  dupLoans.addRaw(Loan("L-DUP", "B1", "M1", kBase, kBase + kDay));
  dupLoans.addRaw(Loan("L-DUP", "B1", "M2", kBase, kBase + 2 * kDay));
  ReportService dupReports(books, dupLoans);
  expect(!dupReports.copyOverdueLoans(asOf, overdue, 4, copied) && copied == 0,
         "overdue report rejects duplicate overdue loan ID");
}

} // namespace

int main() {
  testDefaultReportStructs();
  testEmptyRepositories();
  testInventoryAggregationAndErrors();
  testMostPopularOrderingStabilityAndOrphans();
  testOverdueOrderingBoundariesAndErrors();

  if (failures != 0) {
    std::cerr << failures << " report test(s) failed\n";
    return 1;
  }
  std::cout << "All report tests passed\n";
  return 0;
}
