#include "library_management/services/persistence_service.h"

#include <climits>
#include <ctime>
#include <fstream>
#include <limits>
#include <new>
#include <string>

namespace library_management {
namespace {

const char *const kFormatHeader = "LMS_DATA_V1";
const char kDelimiter = '|';
const char kEscape = '\\';
const int kInitialArrayCapacity = 16;

template <typename T> class DynamicArray {
private:
  T *items;
  int count;
  int capacity;

  DynamicArray(const DynamicArray &) = delete;
  DynamicArray &operator=(const DynamicArray &) = delete;

public:
  DynamicArray() : items(nullptr), count(0), capacity(0) {}
  ~DynamicArray() { delete[] items; }

  bool pushBack(const T &value) {
    if (count == INT_MAX) {
      return false;
    }
    if (count == capacity) {
      const int nextCapacity =
          capacity == 0
              ? kInitialArrayCapacity
              : (capacity <= INT_MAX / 2 ? capacity * 2 : INT_MAX);
      if (nextCapacity == capacity) {
        return false;
      }
      T *grown = new (std::nothrow) T[nextCapacity];
      if (grown == nullptr) {
        return false;
      }
      for (int i = 0; i < count; ++i) {
        grown[i] = items[i];
      }
      delete[] items;
      items = grown;
      capacity = nextCapacity;
    }
    items[count++] = value;
    return true;
  }

  int size() const { return count; }
  const T &operator[](int index) const { return items[index]; }
};

std::string escapeField(const std::string &value) {
  std::string escaped;
  escaped.reserve(value.size());
  for (std::string::size_type i = 0; i < value.size(); ++i) {
    const char ch = value[i];
    if (ch == kEscape) {
      escaped.push_back(kEscape);
      escaped.push_back(kEscape);
    } else if (ch == kDelimiter) {
      escaped.push_back(kEscape);
      escaped.push_back(kDelimiter);
    } else if (ch == '\n') {
      escaped.push_back(kEscape);
      escaped.push_back('n');
    } else if (ch == '\r') {
      escaped.push_back(kEscape);
      escaped.push_back('r');
    } else if (ch == '\0') {
      escaped.push_back(kEscape);
      escaped.push_back('0');
    } else {
      escaped.push_back(ch);
    }
  }
  return escaped;
}

// Splits one escaped record line into fields. Rejects trailing/unknown escapes,
// unescaped CR/LF bytes, and lines exceeding maxFields.
bool splitEscapedRecord(const std::string &line, std::string *fields,
                        int maxFields, int &fieldCount) {
  fieldCount = 0;
  if (maxFields <= 0 || fields == nullptr) {
    return false;
  }

  std::string current;
  for (std::string::size_type i = 0; i < line.size(); ++i) {
    const char ch = line[i];
    if (ch == '\r' || ch == '\n') {
      return false;
    }
    if (ch == kEscape) {
      if (i + 1 >= line.size()) {
        return false;
      }
      const char next = line[++i];
      if (next == kEscape) {
        current.push_back(kEscape);
      } else if (next == kDelimiter) {
        current.push_back(kDelimiter);
      } else if (next == 'n') {
        current.push_back('\n');
      } else if (next == 'r') {
        current.push_back('\r');
      } else if (next == '0') {
        current.push_back('\0');
      } else {
        return false;
      }
    } else if (ch == kDelimiter) {
      if (fieldCount >= maxFields - 1) {
        return false;
      }
      fields[fieldCount++] = current;
      current.clear();
    } else {
      current.push_back(ch);
    }
  }
  fields[fieldCount++] = current;
  return true;
}

std::string formatTime(std::time_t value) {
  const bool isSigned = std::numeric_limits<std::time_t>::is_signed;
  if (isSigned && value < 0) {
    const long long signedValue = static_cast<long long>(value);
    const unsigned long long magnitude =
        static_cast<unsigned long long>(-(signedValue + 1)) + 1ull;
    std::string digits;
    unsigned long long remaining = magnitude;
    while (remaining > 0) {
      digits.push_back(static_cast<char>('0' + (remaining % 10ull)));
      remaining /= 10ull;
    }
    std::string result;
    result.reserve(digits.size() + 1);
    result.push_back('-');
    for (std::string::size_type i = digits.size(); i > 0; --i) {
      result.push_back(digits[i - 1]);
    }
    return result;
  }

  unsigned long long remaining = static_cast<unsigned long long>(value);
  if (remaining == 0) {
    return "0";
  }
  std::string digits;
  while (remaining > 0) {
    digits.push_back(static_cast<char>('0' + (remaining % 10ull)));
    remaining /= 10ull;
  }
  std::string result;
  result.reserve(digits.size());
  for (std::string::size_type i = digits.size(); i > 0; --i) {
    result.push_back(digits[i - 1]);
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

bool parseTimeStrict(const std::string &text, std::time_t &output) {
  if (text.empty()) {
    return false;
  }

  std::string::size_type start = 0;
  bool negative = false;
  if (text[0] == '-') {
    if (!std::numeric_limits<std::time_t>::is_signed || text.size() == 1) {
      return false;
    }
    negative = true;
    start = 1;
  }

  unsigned long long limit = 0;
  if (negative) {
    const long long minSigned =
        static_cast<long long>(std::numeric_limits<std::time_t>::min());
    limit = static_cast<unsigned long long>(-(minSigned + 1)) + 1ull;
  } else {
    limit =
        static_cast<unsigned long long>(std::numeric_limits<std::time_t>::max());
  }

  unsigned long long value = 0;
  for (std::string::size_type i = start; i < text.size(); ++i) {
    const char ch = text[i];
    if (ch < '0' || ch > '9') {
      return false;
    }
    const unsigned long long digit = static_cast<unsigned long long>(ch - '0');
    if (value > (limit - digit) / 10ull) {
      return false;
    }
    value = value * 10ull + digit;
  }

  if (negative) {
    if (value == 0) {
      output = 0;
    } else {
      const long long signedValue = -static_cast<long long>(value - 1ull) - 1;
      output = static_cast<std::time_t>(signedValue);
    }
  } else {
    output = static_cast<std::time_t>(value);
  }
  return true;
}

bool validBook(const Book &book) {
  return !book.getId().empty() && !book.getIsbn().empty() &&
         book.getTotalCopies() >= 0 && book.getAvailableCopies() >= 0 &&
         book.getAvailableCopies() <= book.getTotalCopies();
}

bool validMember(const Member &member) { return !member.getId().empty(); }

bool validLoan(const Loan &loan) {
  if (loan.getId().empty() || loan.getBookId().empty() ||
      loan.getMemberId().empty() || loan.getDueAt() <= loan.getBorrowedAt()) {
    return false;
  }
  if (loan.isReturned()) {
    return loan.getReturnedAt() >= loan.getBorrowedAt();
  }
  return loan.getReturnedAt() == 0;
}

void writeBook(std::ostream &out, const Book &book) {
  out << "BOOK" << kDelimiter << escapeField(book.getId()) << kDelimiter
      << escapeField(book.getTitle()) << kDelimiter
      << escapeField(book.getAuthor()) << kDelimiter
      << escapeField(book.getIsbn()) << kDelimiter
      << escapeField(book.getCategory()) << kDelimiter << book.getTotalCopies()
      << kDelimiter << book.getAvailableCopies() << '\n';
}

void writeMember(std::ostream &out, const Member &member) {
  out << "MEMBER" << kDelimiter << escapeField(member.getId()) << kDelimiter
      << escapeField(member.getName()) << kDelimiter
      << escapeField(member.getContact()) << '\n';
}

void writeLoan(std::ostream &out, const Loan &loan) {
  out << "LOAN" << kDelimiter << escapeField(loan.getId()) << kDelimiter
      << escapeField(loan.getBookId()) << kDelimiter
      << escapeField(loan.getMemberId()) << kDelimiter
      << formatTime(loan.getBorrowedAt()) << kDelimiter
      << formatTime(loan.getDueAt()) << kDelimiter
      << formatTime(loan.getReturnedAt()) << kDelimiter
      << (loan.isReturned() ? '1' : '0') << '\n';
}

bool parseBookRecord(const std::string *fields, int fieldCount, Book &output) {
  if (fieldCount != 8) {
    return false;
  }
  int totalCopies = 0;
  int availableCopies = 0;
  if (!parseNonNegativeInt(fields[6], totalCopies) ||
      !parseNonNegativeInt(fields[7], availableCopies)) {
    return false;
  }
  Book book(fields[1], fields[2], fields[3], fields[4], fields[5], totalCopies,
            availableCopies);
  if (!validBook(book)) {
    return false;
  }
  output = book;
  return true;
}

bool parseMemberRecord(const std::string *fields, int fieldCount,
                       Member &output) {
  if (fieldCount != 4) {
    return false;
  }
  Member member(fields[1], fields[2], fields[3]);
  if (!validMember(member)) {
    return false;
  }
  output = member;
  return true;
}

bool parseLoanRecord(const std::string *fields, int fieldCount, Loan &output) {
  if (fieldCount != 8) {
    return false;
  }
  std::time_t borrowedAt = 0;
  std::time_t dueAt = 0;
  std::time_t returnedAt = 0;
  if (!parseTimeStrict(fields[4], borrowedAt) ||
      !parseTimeStrict(fields[5], dueAt) ||
      !parseTimeStrict(fields[6], returnedAt)) {
    return false;
  }

  bool returned = false;
  if (fields[7] == "1") {
    returned = true;
  } else if (fields[7] == "0") {
    returned = false;
  } else {
    return false;
  }

  if (dueAt <= borrowedAt) {
    return false;
  }
  Loan loan(fields[1], fields[2], fields[3], borrowedAt, dueAt);
  if (returned) {
    if (!loan.markReturned(returnedAt)) {
      return false;
    }
  } else if (returnedAt != 0) {
    return false;
  }

  if (!validLoan(loan)) {
    return false;
  }
  output = loan;
  return true;
}

void clearAll(BookRepository &books, MemberRepository &members,
              LoanRepository &loans) {
  books.clear();
  members.clear();
  loans.clear();
}

} // namespace

// O(b + m + l) time and auxiliary space (plus total serialized string length).
// Copies all records first and validates repository invariants before writing.
bool PersistenceService::save(const std::string &filePath,
                              const BookRepository &books,
                              const MemberRepository &members,
                              const LoanRepository &loans) const {
  if (filePath.empty()) {
    return false;
  }

  const int bookCount = books.size();
  const int memberCount = members.size();
  const int loanCount = loans.size();
  if (bookCount < 0 || memberCount < 0 || loanCount < 0) {
    return false;
  }

  Book *allBooks = nullptr;
  Member *allMembers = nullptr;
  Loan *allLoans = nullptr;

  if (bookCount > 0) {
    allBooks = new (std::nothrow) Book[bookCount];
    int copied = 0;
    if (allBooks == nullptr || !books.copyAll(allBooks, bookCount, copied) ||
        copied != bookCount) {
      delete[] allBooks;
      return false;
    }
    for (int i = 0; i < copied; ++i) {
      if (!validBook(allBooks[i])) {
        delete[] allBooks;
        return false;
      }
    }
  }

  if (memberCount > 0) {
    allMembers = new (std::nothrow) Member[memberCount];
    int copied = 0;
    if (allMembers == nullptr ||
        !members.copyAll(allMembers, memberCount, copied) ||
        copied != memberCount) {
      delete[] allBooks;
      delete[] allMembers;
      return false;
    }
    for (int i = 0; i < copied; ++i) {
      if (!validMember(allMembers[i])) {
        delete[] allBooks;
        delete[] allMembers;
        return false;
      }
    }
  }

  if (loanCount > 0) {
    allLoans = new (std::nothrow) Loan[loanCount];
    int copied = 0;
    if (allLoans == nullptr || !loans.copyAll(allLoans, loanCount, copied) ||
        copied != loanCount) {
      delete[] allBooks;
      delete[] allMembers;
      delete[] allLoans;
      return false;
    }
    for (int i = 0; i < copied; ++i) {
      if (!validLoan(allLoans[i])) {
        delete[] allBooks;
        delete[] allMembers;
        delete[] allLoans;
        return false;
      }
    }
  }

  std::ofstream out(filePath.c_str(), std::ios::binary | std::ios::trunc);
  if (!out.is_open()) {
    delete[] allBooks;
    delete[] allMembers;
    delete[] allLoans;
    return false;
  }

  out << kFormatHeader << '\n';
  for (int i = 0; i < bookCount; ++i) {
    writeBook(out, allBooks[i]);
  }
  for (int i = 0; i < memberCount; ++i) {
    writeMember(out, allMembers[i]);
  }
  for (int i = 0; i < loanCount; ++i) {
    writeLoan(out, allLoans[i]);
  }

  delete[] allBooks;
  delete[] allMembers;
  delete[] allLoans;

  out.flush();
  const bool ok = out.good();
  out.close();
  return ok && !out.fail();
}

// O(fileBytes + b + m + l) parsing and staged load into empty repositories
// (insertion cost also depends on each repository's add() complexity).
// Parses and validates the full file before inserting, and clears all three
// repositories if any insertion fails so no partial state remains.
bool PersistenceService::load(const std::string &filePath,
                              BookRepository &books, MemberRepository &members,
                              LoanRepository &loans) const {
  if (filePath.empty()) {
    return false;
  }
  if (books.size() != 0 || members.size() != 0 || loans.size() != 0) {
    return false;
  }

  std::ifstream in(filePath.c_str(), std::ios::binary);
  if (!in.is_open()) {
    return false;
  }

  std::string line;
  if (!std::getline(in, line)) {
    return false;
  }
  if (!line.empty() && line[line.size() - 1] == '\r') {
    line.erase(line.size() - 1);
  }
  if (line != kFormatHeader) {
    return false;
  }

  DynamicArray<Book> parsedBooks;
  DynamicArray<Member> parsedMembers;
  DynamicArray<Loan> parsedLoans;
  std::string fields[8];

  while (std::getline(in, line)) {
    if (!line.empty() && line[line.size() - 1] == '\r') {
      line.erase(line.size() - 1);
    }

    int fieldCount = 0;
    if (!splitEscapedRecord(line, fields, 8, fieldCount) || fieldCount < 1) {
      return false;
    }

    if (fields[0] == "BOOK") {
      Book book;
      if (!parseBookRecord(fields, fieldCount, book) ||
          !parsedBooks.pushBack(book)) {
        return false;
      }
    } else if (fields[0] == "MEMBER") {
      Member member;
      if (!parseMemberRecord(fields, fieldCount, member) ||
          !parsedMembers.pushBack(member)) {
        return false;
      }
    } else if (fields[0] == "LOAN") {
      Loan loan;
      if (!parseLoanRecord(fields, fieldCount, loan) ||
          !parsedLoans.pushBack(loan)) {
        return false;
      }
    } else {
      return false;
    }
  }

  if (in.bad()) {
    return false;
  }

  for (int i = 0; i < parsedBooks.size(); ++i) {
    if (books.add(parsedBooks[i]) != OperationStatus::success) {
      clearAll(books, members, loans);
      return false;
    }
  }
  for (int i = 0; i < parsedMembers.size(); ++i) {
    if (members.add(parsedMembers[i]) != OperationStatus::success) {
      clearAll(books, members, loans);
      return false;
    }
  }
  for (int i = 0; i < parsedLoans.size(); ++i) {
    if (loans.add(parsedLoans[i]) != OperationStatus::success) {
      clearAll(books, members, loans);
      return false;
    }
  }

  return true;
}

} // namespace library_management
