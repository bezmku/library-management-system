#include "library_management/repositories/book_repository.h"

#include <climits>
#include <new>

namespace library_management {
namespace {

bool validBookRecord(const Book &book) {
  return !book.getId().empty() && !book.getIsbn().empty() &&
         book.getTotalCopies() >= 0 && book.getAvailableCopies() >= 0 &&
         book.getAvailableCopies() <= book.getTotalCopies();
}

} // namespace

InMemoryBookRepository::InMemoryBookRepository()
    : records(0), recordCount(0), recordCapacity(0) {}

InMemoryBookRepository::~InMemoryBookRepository() { delete[] records; }

bool InMemoryBookRepository::reserve(int capacity) {
  if (capacity <= recordCapacity) {
    return true;
  }

  Book *replacement = new (std::nothrow) Book[capacity];
  if (replacement == 0) {
    return false;
  }
  for (int i = 0; i < recordCount; ++i) {
    replacement[i] = records[i];
  }
  delete[] records;
  records = replacement;
  recordCapacity = capacity;
  return true;
}

OperationStatus InMemoryBookRepository::add(const Book &book) {
  if (!validBookRecord(book)) {
    return OperationStatus::invalidInput;
  }

  for (int i = 0; i < recordCount; ++i) {
    if (records[i].getId() == book.getId() ||
        records[i].getIsbn() == book.getIsbn()) {
      return OperationStatus::alreadyExists;
    }
  }

  if (recordCount == INT_MAX) {
    return OperationStatus::capacityExceeded;
  }
  if (recordCount == recordCapacity) {
    const int nextCapacity =
        recordCapacity == 0
            ? 8
            : (recordCapacity <= INT_MAX / 2 ? recordCapacity * 2 : INT_MAX);
    if (nextCapacity == recordCapacity || !reserve(nextCapacity)) {
      return OperationStatus::storageError;
    }
  }

  records[recordCount++] = book;
  return OperationStatus::success;
}

OperationStatus InMemoryBookRepository::update(const Book &book) {
  if (!validBookRecord(book)) {
    return OperationStatus::invalidInput;
  }

  int existingIndex = -1;
  for (int i = 0; i < recordCount; ++i) {
    if (records[i].getId() == book.getId()) {
      existingIndex = i;
    }
  }
  if (existingIndex < 0) {
    return OperationStatus::notFound;
  }
  for (int i = 0; i < recordCount; ++i) {
    if (i != existingIndex && records[i].getIsbn() == book.getIsbn()) {
      return OperationStatus::alreadyExists;
    }
  }

  records[existingIndex] = book;
  return OperationStatus::success;
}

OperationStatus InMemoryBookRepository::removeById(const std::string &id) {
  if (id.empty()) {
    return OperationStatus::invalidInput;
  }

  for (int i = 0; i < recordCount; ++i) {
    if (records[i].getId() == id) {
      for (int j = i + 1; j < recordCount; ++j) {
        records[j - 1] = records[j];
      }
      --recordCount;
      return OperationStatus::success;
    }
  }
  return OperationStatus::notFound;
}

bool InMemoryBookRepository::findById(const std::string &id,
                                      Book &output) const {
  if (id.empty()) {
    return false;
  }
  for (int i = 0; i < recordCount; ++i) {
    if (records[i].getId() == id) {
      output = records[i];
      return true;
    }
  }
  return false;
}

bool InMemoryBookRepository::findByIsbn(const std::string &isbn,
                                        Book &output) const {
  if (isbn.empty()) {
    return false;
  }
  for (int i = 0; i < recordCount; ++i) {
    if (records[i].getIsbn() == isbn) {
      output = records[i];
      return true;
    }
  }
  return false;
}

bool InMemoryBookRepository::copyAll(Book *output, int capacity,
                                     int &copied) const {
  copied = 0;
  if (capacity < 0 || (capacity > 0 && output == 0)) {
    return false;
  }

  const int countToCopy = recordCount < capacity ? recordCount : capacity;
  for (int i = 0; i < countToCopy; ++i) {
    output[i] = records[i];
  }
  copied = countToCopy;
  return countToCopy == recordCount;
}

int InMemoryBookRepository::size() const { return recordCount; }

void InMemoryBookRepository::clear() { recordCount = 0; }

} // namespace library_management