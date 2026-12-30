#include "library_management/repositories/in_memory_loan_repository.h"

#include <new>

namespace library_management {

namespace {

const int kInitialCapacity = 16;

} // namespace

InMemoryLoanRepository::InMemoryLoanRepository()
    : items(nullptr), itemCount(0), itemCapacity(0) {}

InMemoryLoanRepository::~InMemoryLoanRepository() { delete[] items; }

int InMemoryLoanRepository::indexOf(const std::string &id) const {
  for (int i = 0; i < itemCount; ++i) {
    if (items[i].getId() == id) {
      return i;
    }
  }
  return -1;
}

bool InMemoryLoanRepository::ensureCapacity(int required) {
  if (required <= itemCapacity) {
    return true;
  }

  int newCapacity = itemCapacity == 0 ? kInitialCapacity : itemCapacity * 2;
  while (newCapacity < required) {
    newCapacity *= 2;
  }

  Loan *grown = new (std::nothrow) Loan[newCapacity];
  if (grown == nullptr) {
    return false;
  }
  for (int i = 0; i < itemCount; ++i) {
    grown[i] = items[i];
  }
  delete[] items;
  items = grown;
  itemCapacity = newCapacity;
  return true;
}

// O(1) amortised. Rejects empty and duplicate IDs.
OperationStatus InMemoryLoanRepository::add(const Loan &loan) {
  if (loan.getId().empty()) {
    return OperationStatus::invalidInput;
  }
  if (indexOf(loan.getId()) >= 0) {
    return OperationStatus::alreadyExists;
  }
  if (!ensureCapacity(itemCount + 1)) {
    return OperationStatus::storageError;
  }
  items[itemCount] = loan;
  ++itemCount;
  return OperationStatus::success;
}

// O(n). Replaces the stored loan that has the same ID.
OperationStatus InMemoryLoanRepository::update(const Loan &loan) {
  if (loan.getId().empty()) {
    return OperationStatus::invalidInput;
  }
  const int index = indexOf(loan.getId());
  if (index < 0) {
    return OperationStatus::notFound;
  }
  items[index] = loan;
  return OperationStatus::success;
}

// O(n).
bool InMemoryLoanRepository::findById(const std::string &id,
                                      Loan &output) const {
  if (id.empty()) {
    return false;
  }
  const int index = indexOf(id);
  if (index < 0) {
    return false;
  }
  output = items[index];
  return true;
}

// O(n). Writes matches up to capacity, then reports false if any were left out.
bool InMemoryLoanRepository::copyByMemberId(const std::string &memberId,
                                            Loan *output, int capacity,
                                            int &copied) const {
  copied = 0;
  if (memberId.empty() || capacity < 0 || (capacity > 0 && output == nullptr)) {
    return false;
  }

  bool fits = true;
  for (int i = 0; i < itemCount; ++i) {
    if (items[i].getMemberId() != memberId) {
      continue;
    }
    if (copied < capacity) {
      output[copied] = items[i];
      ++copied;
    } else {
      fits = false;
    }
  }
  return fits;
}

// O(n). Writes up to capacity loans, then reports false if any were left out.
bool InMemoryLoanRepository::copyAll(Loan *output, int capacity,
                                     int &copied) const {
  copied = 0;
  if (capacity < 0 || (capacity > 0 && output == nullptr)) {
    return false;
  }

  bool fits = true;
  for (int i = 0; i < itemCount; ++i) {
    if (copied < capacity) {
      output[copied] = items[i];
      ++copied;
    } else {
      fits = false;
    }
  }
  return fits;
}

// O(1).
int InMemoryLoanRepository::size() const { return itemCount; }

// O(n) for the deletion in delete[].
void InMemoryLoanRepository::clear() {
  delete[] items;
  items = nullptr;
  itemCount = 0;
  itemCapacity = 0;
}

} // namespace library_management
