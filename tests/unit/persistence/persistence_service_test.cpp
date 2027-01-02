// Unit tests for library_management::PersistenceService.
// Uses local fake repositories so it has no dependency on catalog,
// circulation, or UI implementations.

#include "library_management/services/persistence_service.h"

#include <cstdio>
#include <fstream>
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

const int kMaxRecords = 128;
const std::time_t kBase = 1700000000;
const std::time_t kDay = 86400;

class FakeBookRepository : public BookRepository {
private:
  Book items[kMaxRecords];
  int count;
  bool failCopyAll;
  int failAddAt;

  int indexOf(const std::string &id) const {
    for (int i = 0; i < count; ++i) {
      if (items[i].getId() == id) {
        return i;
      }
    }
    return -1;
  }

public:
  FakeBookRepository() : count(0), failCopyAll(false), failAddAt(-1) {}

  void setFailCopyAll(bool fail) { failCopyAll = fail; }
  void setFailAddAt(int index) { failAddAt = index; }

  OperationStatus addRaw(const Book &book) {
    if (count >= kMaxRecords) {
      return OperationStatus::storageError;
    }
    items[count++] = book;
    return OperationStatus::success;
  }

  OperationStatus add(const Book &book) override {
    if (failAddAt >= 0 && count == failAddAt) {
      return OperationStatus::storageError;
    }
    if (book.getId().empty() || book.getIsbn().empty() ||
        book.getTotalCopies() < 0 || book.getAvailableCopies() < 0 ||
        book.getAvailableCopies() > book.getTotalCopies()) {
      return OperationStatus::invalidInput;
    }
    if (indexOf(book.getId()) >= 0) {
      return OperationStatus::alreadyExists;
    }
    for (int i = 0; i < count; ++i) {
      if (items[i].getIsbn() == book.getIsbn()) {
        return OperationStatus::alreadyExists;
      }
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
    if (member.getId().empty()) {
      return OperationStatus::invalidInput;
    }
    if (indexOf(member.getId()) >= 0) {
      return OperationStatus::alreadyExists;
    }
    if (count >= kMaxRecords) {
      return OperationStatus::storageError;
    }
    items[count++] = member;
    return OperationStatus::success;
  }

  OperationStatus update(const Member &member) override {
    const int index = indexOf(member.getId());
    if (index < 0) {
      return OperationStatus::notFound;
    }
    items[index] = member;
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

  bool findById(const std::string &id, Member &output) const override {
    const int index = indexOf(id);
    if (index < 0) {
      return false;
    }
    output = items[index];
    return true;
  }

  bool copyAll(Member *output, int capacity, int &copied) const override {
    copied = 0;
    if (capacity < 0 || (capacity > 0 && output == nullptr)) {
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

  int indexOf(const std::string &id) const {
    for (int i = 0; i < count; ++i) {
      if (items[i].getId() == id) {
        return i;
      }
    }
    return -1;
  }

public:
  FakeLoanRepository() : count(0) {}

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
    if (capacity < 0 || (capacity > 0 && output == nullptr)) {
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

std::string tempPath(const std::string &name) {
  return "lms_persistence_test_" + name;
}

void writeRawFile(const std::string &path, const std::string &content) {
  std::ofstream out(path.c_str(), std::ios::binary | std::ios::trunc);
  out.write(content.data(), static_cast<std::streamsize>(content.size()));
  out.close();
}

void assertAllEmpty(const FakeBookRepository &books,
                    const FakeMemberRepository &members,
                    const FakeLoanRepository &loans, const char *message) {
  expect(books.size() == 0 && members.size() == 0 && loans.size() == 0,
         message);
}

void testEmptyRoundTrip() {
  const std::string path = tempPath("empty.lms");
  PersistenceService service;
  FakeBookRepository books, loadedBooks;
  FakeMemberRepository members, loadedMembers;
  FakeLoanRepository loans, loadedLoans;

  expect(service.save(path, books, members, loans),
         "saving empty repositories succeeds");
  expect(service.load(path, loadedBooks, loadedMembers, loadedLoans),
         "loading empty repositories succeeds");
  assertAllEmpty(loadedBooks, loadedMembers, loadedLoans,
                 "loaded empty repositories remain empty");
  std::remove(path.c_str());
}

void testFullRoundTripWithEscapingAndSpacesInPath() {
  const std::string path = tempPath("special chars path.lms");
  PersistenceService service;
  FakeBookRepository books, loadedBooks;
  FakeMemberRepository members, loadedMembers;
  FakeLoanRepository loans, loadedLoans;

  std::string nulField = "A";
  nulField.push_back('\0');
  nulField += "B";

  books.add(Book("B|1\\x", "Title|With\\Pipes\nAnd\r\nLines",
                 "Author, \"Quoted\"", "ISBN|001", nulField, 4, 2));
  books.add(Book("B-UTF8", "\xe1\x88\x98\xe1\x8c\xbd\xe1\x88\x90\xe1\x8d\x8d",
                 "", "ISBN-2", "", 1, 1));
  members.add(Member("M|1", "Fikiretsion\\Tasew\nNote",
                     "user|1@example.com\r\nline2"));
  members.add(Member("M-2", "", ""));

  Loan active("L-ACT", "B|1\\x", "M|1", kBase, kBase + 14 * kDay);
  Loan returned("L-RET", "REMOVED-BOOK", "REMOVED-MEMBER", kBase,
                kBase + 7 * kDay);
  expect(returned.markReturned(kBase + 10 * kDay), "mark returned loan");
  loans.add(active);
  loans.add(returned);

  expect(service.save(path, books, members, loans),
         "save handles delimiters, escapes, CRLF, NUL, UTF-8, and path spaces");
  expect(service.load(path, loadedBooks, loadedMembers, loadedLoans),
         "load restores saved file cleanly");
  expect(loadedBooks.size() == 2 && loadedMembers.size() == 2 &&
             loadedLoans.size() == 2,
         "all record counts round-trip");

  Book b1, b2;
  expect(loadedBooks.findById("B|1\\x", b1), "escaped book ID found");
  expect(b1.getTitle() == "Title|With\\Pipes\nAnd\r\nLines" &&
             b1.getAuthor() == "Author, \"Quoted\"" &&
             b1.getIsbn() == "ISBN|001" && b1.getCategory() == nulField &&
             b1.getTotalCopies() == 4 && b1.getAvailableCopies() == 2,
         "escaped book fields round-trip losslessly");
  expect(loadedBooks.findById("B-UTF8", b2) &&
             b2.getTitle() ==
                 "\xe1\x88\x98\xe1\x8c\xbd\xe1\x88\x90\xe1\x8d\x8d" &&
             b2.getAuthor().empty() && b2.getCategory().empty(),
         "UTF-8 and empty optional book fields round-trip");

  Member m1, m2;
  expect(loadedMembers.findById("M|1", m1) &&
             m1.getName() == "Fikiretsion\\Tasew\nNote" &&
             m1.getContact() == "user|1@example.com\r\nline2",
         "escaped member fields round-trip losslessly");
  expect(loadedMembers.findById("M-2", m2) && m2.getName().empty() &&
             m2.getContact().empty(),
         "empty optional member fields round-trip");

  Loan l1, l2;
  expect(loadedLoans.findById("L-ACT", l1) && !l1.isReturned() &&
             l1.getReturnedAt() == 0 && l1.getBookId() == "B|1\\x" &&
             l1.getMemberId() == "M|1" && l1.getBorrowedAt() == kBase &&
             l1.getDueAt() == kBase + 14 * kDay,
         "active loan round-trips losslessly");
  expect(loadedLoans.findById("L-RET", l2) && l2.isReturned() &&
             l2.getBookId() == "REMOVED-BOOK" &&
             l2.getMemberId() == "REMOVED-MEMBER" &&
             l2.getReturnedAt() == kBase + 10 * kDay,
         "returned historical loan round-trips losslessly");

  std::remove(path.c_str());
}

void testCrlfInterleavedAndNoTrailingNewline() {
  const std::string path = tempPath("crlf.lms");
  const std::string content =
      "LMS_DATA_V1\r\n"
      "LOAN|L1|B1|M1|1000|2000|0|0\r\n"
      "MEMBER|M1|Alice|a@b.c\r\n"
      "BOOK|B1|Dune|Frank|999|SciFi|3|2";
  writeRawFile(path, content);

  PersistenceService service;
  FakeBookRepository books;
  FakeMemberRepository members;
  FakeLoanRepository loans;
  expect(service.load(path, books, members, loans),
         "load accepts CRLF, interleaved tags, and missing final newline");
  expect(books.size() == 1 && members.size() == 1 && loans.size() == 1,
         "all interleaved records are loaded");
  std::remove(path.c_str());
}

void testSaveValidationAndExistingFileProtection() {
  const std::string path = tempPath("valid_protect.lms");
  PersistenceService service;
  FakeBookRepository goodBooks, badBooks, reloadedBooks;
  FakeMemberRepository members, reloadedMembers;
  FakeLoanRepository goodLoans, badLoans, reloadedLoans;

  goodBooks.add(Book("B1", "Keep", "Author", "111", "Cat", 1, 1));
  expect(service.save(path, goodBooks, members, goodLoans),
         "initial valid save succeeds");

  expect(!service.save("", goodBooks, members, goodLoans),
         "save rejects empty path");
  expect(!service.save("no_such_dir_xyz/data.lms", goodBooks, members,
                       goodLoans),
         "save fails on nonexistent directory");

  // Corrupted book does not overwrite the existing valid file.
  badBooks.addRaw(Book("B-bad", "Bad", "A", "222", "C", 1, 5));
  expect(!service.save(path, badBooks, members, goodLoans),
         "save rejects book with availableCopies > totalCopies");

  // Corrupted loan does not overwrite the existing valid file.
  badLoans.addRaw(Loan("L-bad", "B1", "M1", 2000, 1000));
  expect(!service.save(path, goodBooks, members, badLoans),
         "save rejects loan with dueAt <= borrowedAt");

  // copyAll failure does not overwrite the existing valid file.
  goodBooks.setFailCopyAll(true);
  expect(!service.save(path, goodBooks, members, goodLoans),
         "save fails when repository copyAll fails");
  goodBooks.setFailCopyAll(false);

  expect(service.load(path, reloadedBooks, reloadedMembers, reloadedLoans) &&
             reloadedBooks.size() == 1,
         "failed saves leave prior file intact");
  std::remove(path.c_str());
}

void testMalformedInputsAreRejectedAtomically() {
  const std::string path = tempPath("malformed.lms");
  PersistenceService service;

  const char *const cases[] = {
      // Empty file
      "",
      // Wrong header
      "WRONG_HEADER\n",
      // Unknown record tag
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|1|1\nWIDGET|W1\n",
      // Too few / too many fields
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|1\n",
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|1|1|EXTRA\n",
      "LMS_DATA_V1\nMEMBER|M1|Name\n",
      "LMS_DATA_V1\nMEMBER|M1|Name|Contact|Extra\n",
      "LMS_DATA_V1\nLOAN|L1|B1|M1|10|20|0\n",
      // Trailing dangling backslash and unknown escape
      "LMS_DATA_V1\nBOOK|B1|T\\|A|I|C|1|1\n",
      "LMS_DATA_V1\nMEMBER|M1|Bad\\xName|c\n",
      // Mid-line raw CR
      "LMS_DATA_V1\nMEMBER|M1|Bad\rName|c\n",
      // Invalid numeric fields and overflow
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|1abc|1\n",
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|-1|0\n",
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|999999999999999|0\n",
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|1|2\n",
      // Invalid loan fields and timestamps
      "LMS_DATA_V1\nLOAN|L1|B1|M1|200|100|0|0\n",
      "LMS_DATA_V1\nLOAN|L1|B1|M1|100|200|150|0\n",
      "LMS_DATA_V1\nLOAN|L1|B1|M1|100|200|50|1\n",
      "LMS_DATA_V1\nLOAN|L1|B1|M1|100|200|0|2\n",
      // Corruption after valid records (must not partially load)
      "LMS_DATA_V1\nBOOK|B1|T|A|I|C|1|1\nMEMBER|M1|A|C\nCORRUPT\n",
      // Duplicate book ID
      "LMS_DATA_V1\nBOOK|B1|T1|A|I1|C|1|1\nMEMBER|M1|A|C\n"
      "BOOK|B1|T2|A|I2|C|1|1\n",
      // Duplicate ISBN
      "LMS_DATA_V1\nBOOK|B1|T1|A|I1|C|1|1\nMEMBER|M1|A|C\n"
      "BOOK|B2|T2|A|I1|C|1|1\n",
      // Duplicate loan ID after valid book & member
      "LMS_DATA_V1\nBOOK|B1|T1|A|I1|C|1|1\nMEMBER|M1|A|C\n"
      "LOAN|L1|B1|M1|100|200|0|0\nLOAN|L1|B1|M1|100|200|0|0\n",
  };
  const int caseCount = static_cast<int>(sizeof(cases) / sizeof(cases[0]));

  for (int i = 0; i < caseCount; ++i) {
    writeRawFile(path, cases[i]);
    FakeBookRepository books;
    FakeMemberRepository members;
    FakeLoanRepository loans;
    if (service.load(path, books, members, loans)) {
      std::cerr << "FAIL: malformed case " << i << " unexpectedly loaded\n";
      ++failures;
    }
    assertAllEmpty(books, members, loans,
                   "failed load leaves all repositories empty");
  }

  // Empty path and missing file.
  {
    FakeBookRepository books;
    FakeMemberRepository members;
    FakeLoanRepository loans;
    expect(!service.load("", books, members, loans),
           "load rejects empty path");
    expect(!service.load(tempPath("does_not_exist_12345.lms"), books, members,
                         loans),
           "load fails on missing file");
    assertAllEmpty(books, members, loans, "missing file leaves repos empty");
  }

  // Non-empty destination repository is rejected without mutation.
  {
    writeRawFile(path, "LMS_DATA_V1\nBOOK|B2|Other|A|I2|C|1|1\n");
    FakeBookRepository books;
    FakeMemberRepository members;
    FakeLoanRepository loans;
    books.add(Book("B1", "Existing", "A", "I1", "C", 1, 1));
    expect(!service.load(path, books, members, loans),
           "load rejects non-empty repositories");
    Book existing;
    expect(books.size() == 1 && books.findById("B1", existing) &&
               members.size() == 0 && loans.size() == 0,
           "rejected load preserves existing repository contents");
  }

  // Mid-load repository add() failure rolls back prior inserts.
  {
    writeRawFile(path,
                 "LMS_DATA_V1\n"
                 "BOOK|B1|One|A|I1|C|1|1\n"
                 "BOOK|B2|Two|A|I2|C|1|1\n"
                 "MEMBER|M1|Alice|a@b.c\n");
    FakeBookRepository books;
    FakeMemberRepository members;
    FakeLoanRepository loans;
    books.setFailAddAt(1);
    expect(!service.load(path, books, members, loans),
           "load fails when repository add returns storageError");
    assertAllEmpty(books, members, loans,
                   "mid-load storageError rolls back all repositories");
  }

  std::remove(path.c_str());
}

void testDynamicGrowthManyRecords() {
  const std::string path = tempPath("many.lms");
  PersistenceService service;
  FakeBookRepository books, loadedBooks;
  FakeMemberRepository members, loadedMembers;
  FakeLoanRepository loans, loadedLoans;

  const int recordCount = 50;
  for (int i = 0; i < recordCount; ++i) {
    const std::string suffix = std::to_string(i);
    books.add(Book("B-" + suffix, "Book " + suffix, "Author " + suffix,
                   "ISBN-" + suffix, "Cat", 2, i % 3 == 0 ? 1 : 2));
    members.add(Member("M-" + suffix, "Member " + suffix,
                       "m" + suffix + "@example.com"));
    loans.add(Loan("L-" + suffix, "B-" + suffix, "M-" + suffix, kBase + i,
                   kBase + i + kDay));
  }

  expect(service.save(path, books, members, loans),
         "save handles 50 records per type");
  expect(service.load(path, loadedBooks, loadedMembers, loadedLoans),
         "load grows dynamic arrays past initial capacity");
  expect(loadedBooks.size() == recordCount &&
             loadedMembers.size() == recordCount &&
             loadedLoans.size() == recordCount,
         "all 50 records per type round-trip");

  Book lastBook;
  expect(loadedBooks.findById("B-49", lastBook) &&
             lastBook.getTitle() == "Book 49" &&
             lastBook.getAvailableCopies() == 2,
         "last loaded record matches");
  std::remove(path.c_str());
}

} // namespace

int main() {
  testEmptyRoundTrip();
  testFullRoundTripWithEscapingAndSpacesInPath();
  testCrlfInterleavedAndNoTrailingNewline();
  testSaveValidationAndExistingFileProtection();
  testMalformedInputsAreRejectedAtomically();
  testDynamicGrowthManyRecords();

  if (failures != 0) {
    std::cerr << failures << " persistence test(s) failed\n";
    return 1;
  }
  std::cout << "All persistence tests passed\n";
  return 0;
}
