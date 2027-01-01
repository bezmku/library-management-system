#include "library_management/repositories/member_repository.h"

#include <climits>
#include <new>

namespace library_management {

InMemoryMemberRepository::InMemoryMemberRepository()
    : records(0), recordCount(0), recordCapacity(0) {}

InMemoryMemberRepository::~InMemoryMemberRepository() { delete[] records; }

bool InMemoryMemberRepository::reserve(int capacity) {
  if (capacity <= recordCapacity) {
    return true;
  }

  Member *replacement = new (std::nothrow) Member[capacity];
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

OperationStatus InMemoryMemberRepository::add(const Member &member) {
  if (member.getId().empty()) {
    return OperationStatus::invalidInput;
  }
  for (int i = 0; i < recordCount; ++i) {
    if (records[i].getId() == member.getId()) {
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

  records[recordCount++] = member;
  return OperationStatus::success;
}

OperationStatus InMemoryMemberRepository::update(const Member &member) {
  if (member.getId().empty()) {
    return OperationStatus::invalidInput;
  }
  for (int i = 0; i < recordCount; ++i) {
    if (records[i].getId() == member.getId()) {
      records[i] = member;
      return OperationStatus::success;
    }
  }
  return OperationStatus::notFound;
}

OperationStatus InMemoryMemberRepository::removeById(const std::string &id) {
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

bool InMemoryMemberRepository::findById(const std::string &id,
                                        Member &output) const {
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

bool InMemoryMemberRepository::copyAll(Member *output, int capacity,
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

int InMemoryMemberRepository::size() const { return recordCount; }

void InMemoryMemberRepository::clear() { recordCount = 0; }

} // namespace library_management