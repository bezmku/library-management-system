#include "library_management/services/report_service.h"

#include "library_management/data_structures/hash_table.h"
#include "library_management/data_structures/min_heap.h"

#include <climits>
#include <new>
#include <string>

namespace library_management {
namespace {

int chooseBucketCount(int itemCount) {
  if (itemCount <= 0) {
    return 101;
  }
  if (itemCount <= (INT_MAX - 1) / 2) {
    return itemCount * 2 + 1;
  }
  return itemCount;
}

std::string intToString(int value) {
  if (value == 0) {
    return "0";
  }
  char buffer[32];
  int length = 0;
  unsigned int remaining =
      value < 0 ? static_cast<unsigned int>(-(value + 1)) + 1u
                : static_cast<unsigned int>(value);
  while (remaining > 0) {
    buffer[length++] = static_cast<char>('0' + (remaining % 10u));
    remaining /= 10u;
  }
  if (value < 0) {
    buffer[length++] = '-';
  }
  std::string result;
  result.reserve(static_cast<std::string::size_type>(length));
  for (int i = length - 1; i >= 0; --i) {
    result.push_back(buffer[i]);
  }
  return result;
}

bool parseNonNegativeInt(const std::string &text, int &output) {
  if (text.empty()) {
    return false;
  }
  unsigned long long value = 0;
  const unsigned long long maxVal = static_cast<unsigned long long>(INT_MAX);
  for (std::string::size_type i = 0; i < text.size(); ++i) {
    const char ch = text[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    const unsigned long long digit = static_cast<unsigned long long>(ch - '0');
    if (value > (maxVal - digit) / 10ull) {
      return false;
    }
    value = value * 10ull + digit;
  }
  output = static_cast<int>(value);
  return true;
}

// Returns true when left should precede right (or tie, preserving stability):
// checkoutCount descending, then book title ascending.
bool comesBeforeOrTies(const PopularBookReport &left,
                       const PopularBookReport &right) {
  if (left.checkoutCount != right.checkoutCount) {
    return left.checkoutCount > right.checkoutCount;
  }
  return left.book.getTitle() <= right.book.getTitle();
}

// Stable O(n log n) time, O(n) auxiliary space merge sort over raw arrays.
void mergeSortPopularRange(PopularBookReport *items,
                           PopularBookReport *scratch, int begin, int end) {
  if (end - begin < 2) {
    return;
  }
  const int middle = begin + (end - begin) / 2;
  mergeSortPopularRange(items, scratch, begin, middle);
  mergeSortPopularRange(items, scratch, middle, end);

  int left = begin;
  int right = middle;
  int out = begin;
  while (left < middle && right < end) {
    if (comesBeforeOrTies(items[left], items[right])) {
      scratch[out++] = items[left++];
    } else {
      scratch[out++] = items[right++];
    }
  }
  while (left < middle) {
    scratch[out++] = items[left++];
  }
  while (right < end) {
    scratch[out++] = items[right++];
  }
  for (int i = begin; i < end; ++i) {
    items[i] = scratch[i];
  }
}

bool sortPopularReports(PopularBookReport *items, int count) {
  if (count <= 1) {
    return true;
  }
  if (items == nullptr) {
    return false;
  }
  PopularBookReport *scratch = new (std::nothrow) PopularBookReport[count];
  if (scratch == nullptr) {
    return false;
  }
  mergeSortPopularRange(items, scratch, 0, count);
  delete[] scratch;
  return true;
}

} // namespace

InventoryReport::InventoryReport()
    : bookTitles(0), totalCopies(0), availableCopies(0), checkedOutCopies(0) {}

PopularBookReport::PopularBookReport() : book(), checkoutCount(0) {}

ReportService::ReportService(BookRepository &books, LoanRepository &loans)
    : books(books), loans(loans) {}

// O(b) time and O(b) auxiliary space, where b is the number of catalog titles.
// Leaves output unchanged if repository copying fails, copy counts are invalid,
// or any aggregate total would overflow int.
bool ReportService::getInventory(InventoryReport &output) const {
  const int bookCount = books.size();
  if (bookCount < 0) {
    return false;
  }

  InventoryReport report;
  if (bookCount == 0) {
    output = report;
    return true;
  }

  Book *allBooks = new (std::nothrow) Book[bookCount];
  if (allBooks == nullptr) {
    return false;
  }

  int copied = 0;
  if (!books.copyAll(allBooks, bookCount, copied) || copied != bookCount) {
    delete[] allBooks;
    return false;
  }

  for (int i = 0; i < copied; ++i) {
    const int total = allBooks[i].getTotalCopies();
    const int available = allBooks[i].getAvailableCopies();
    if (total < 0 || available < 0 || available > total) {
      delete[] allBooks;
      return false;
    }
    const int checkedOut = total - available;
    if (report.totalCopies > INT_MAX - total ||
        report.availableCopies > INT_MAX - available ||
        report.checkedOutCopies > INT_MAX - checkedOut) {
      delete[] allBooks;
      return false;
    }
    report.totalCopies += total;
    report.availableCopies += available;
    report.checkedOutCopies += checkedOut;
  }

  delete[] allBooks;
  report.bookTitles = copied;
  output = report;
  return true;
}

// Expected O(b + l + b log b) time and O(b + l) auxiliary space, where b is
// the number of books and l is the number of loans (active and returned).
// Loans referencing book IDs no longer in the catalog are ignored.
// Ties in checkout count and title preserve repository order (stable sort).
bool ReportService::copyMostPopularBooks(PopularBookReport *output,
                                         int capacity, int &copied) const {
  copied = 0;
  if (capacity < 0 || (capacity > 0 && output == nullptr)) {
    return false;
  }

  const int bookCount = books.size();
  const int loanCount = loans.size();
  if (bookCount < 0 || loanCount < 0) {
    return false;
  }
  if (bookCount == 0) {
    return true;
  }

  Book *allBooks = new (std::nothrow) Book[bookCount];
  PopularBookReport *ranked = new (std::nothrow) PopularBookReport[bookCount];
  if (allBooks == nullptr || ranked == nullptr) {
    delete[] allBooks;
    delete[] ranked;
    return false;
  }

  int booksLoaded = 0;
  if (!books.copyAll(allBooks, bookCount, booksLoaded) ||
      booksLoaded != bookCount) {
    delete[] allBooks;
    delete[] ranked;
    return false;
  }

  HashTable indexByBookId(chooseBucketCount(booksLoaded));
  for (int i = 0; i < booksLoaded; ++i) {
    ranked[i].book = allBooks[i];
    ranked[i].checkoutCount = 0;
    if (!allBooks[i].getId().empty()) {
      indexByBookId.put(allBooks[i].getId(), intToString(i));
    }
  }
  delete[] allBooks;
  allBooks = nullptr;

  if (loanCount > 0) {
    Loan *allLoans = new (std::nothrow) Loan[loanCount];
    if (allLoans == nullptr) {
      delete[] ranked;
      return false;
    }
    int loansLoaded = 0;
    if (!loans.copyAll(allLoans, loanCount, loansLoaded) ||
        loansLoaded != loanCount) {
      delete[] allLoans;
      delete[] ranked;
      return false;
    }

    std::string indexText;
    for (int i = 0; i < loansLoaded; ++i) {
      const std::string &bookId = allLoans[i].getBookId();
      if (bookId.empty() || !indexByBookId.get(bookId, indexText)) {
        continue;
      }
      int index = 0;
      if (!parseNonNegativeInt(indexText, index) || index >= booksLoaded) {
        delete[] allLoans;
        delete[] ranked;
        return false;
      }
      if (ranked[index].checkoutCount == INT_MAX) {
        delete[] allLoans;
        delete[] ranked;
        return false;
      }
      ++ranked[index].checkoutCount;
    }
    delete[] allLoans;
  }

  if (!sortPopularReports(ranked, booksLoaded)) {
    delete[] ranked;
    return false;
  }

  const int countToCopy = booksLoaded < capacity ? booksLoaded : capacity;
  for (int i = 0; i < countToCopy; ++i) {
    output[i] = ranked[i];
  }
  copied = countToCopy;
  delete[] ranked;
  return countToCopy == booksLoaded;
}

// Expected O(l + k log k) time and O(l + k) auxiliary space, where l is total
// loans and k is the number of overdue loans. Overdue loans are ordered by
// earliest dueAt first (most overdue first), then loanId ascending, via the
// project's MinHeap and HashTable.
bool ReportService::copyOverdueLoans(std::time_t asOf, Loan *output,
                                     int capacity, int &copied) const {
  copied = 0;
  if (capacity < 0 || (capacity > 0 && output == nullptr)) {
    return false;
  }

  const int loanCount = loans.size();
  if (loanCount < 0) {
    return false;
  }
  if (loanCount == 0) {
    return true;
  }

  Loan *allLoans = new (std::nothrow) Loan[loanCount];
  if (allLoans == nullptr) {
    return false;
  }

  int loansLoaded = 0;
  if (!loans.copyAll(allLoans, loanCount, loansLoaded) ||
      loansLoaded != loanCount) {
    delete[] allLoans;
    return false;
  }

  int overdueCount = 0;
  for (int i = 0; i < loansLoaded; ++i) {
    if (allLoans[i].isOverdue(asOf)) {
      if (allLoans[i].getId().empty()) {
        delete[] allLoans;
        return false;
      }
      ++overdueCount;
    }
  }

  if (overdueCount == 0) {
    delete[] allLoans;
    return true;
  }

  MinHeap overdueHeap(overdueCount);
  HashTable indexByLoanId(chooseBucketCount(overdueCount));
  for (int i = 0; i < loansLoaded; ++i) {
    if (!allLoans[i].isOverdue(asOf)) {
      continue;
    }
    const std::string &loanId = allLoans[i].getId();
    std::string existing;
    if (indexByLoanId.get(loanId, existing)) {
      delete[] allLoans;
      return false;
    }
    if (!indexByLoanId.put(loanId, intToString(i)) ||
        !overdueHeap.push(DueDateEntry(allLoans[i].getDueAt(), loanId))) {
      delete[] allLoans;
      return false;
    }
  }

  const int countToCopy = overdueCount < capacity ? overdueCount : capacity;
  DueDateEntry entry;
  std::string indexText;
  for (int i = 0; i < countToCopy; ++i) {
    if (!overdueHeap.pop(entry) || !indexByLoanId.get(entry.loanId, indexText)) {
      delete[] allLoans;
      return false;
    }
    int index = 0;
    if (!parseNonNegativeInt(indexText, index) || index >= loansLoaded) {
      delete[] allLoans;
      return false;
    }
    output[i] = allLoans[index];
    ++copied;
  }

  delete[] allLoans;
  return overdueHeap.isEmpty();
}

} // namespace library_management
