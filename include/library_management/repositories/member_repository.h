#ifndef LIBRARY_MANAGEMENT_MEMBER_REPOSITORY_H
#define LIBRARY_MANAGEMENT_MEMBER_REPOSITORY_H

#include "library_management/common/operation_status.h"
#include "library_management/domain/member.h"

#include <string>

namespace library_management {

// Storage contract. Implementations own stored records, not caller objects.
class MemberRepository {
public:
  virtual ~MemberRepository() {}

  virtual OperationStatus add(const Member &member) = 0;
  virtual OperationStatus update(const Member &member) = 0;
  virtual OperationStatus removeById(const std::string &id) = 0;
  virtual bool findById(const std::string &id, Member &output) const = 0;

  // Copies at most capacity records. Returns false if arguments are invalid
  // or records do not all fit; copied reports the number actually written.
  virtual bool copyAll(Member *output, int capacity, int &copied) const = 0;
  virtual int size() const = 0;
  virtual void clear() = 0;
};

class InMemoryMemberRepository : public MemberRepository {
private:
  Member *records;
  int recordCount;
  int recordCapacity;

  bool reserve(int capacity);

public:
  InMemoryMemberRepository();
  ~InMemoryMemberRepository();

  InMemoryMemberRepository(const InMemoryMemberRepository &) = delete;
  InMemoryMemberRepository &
  operator=(const InMemoryMemberRepository &) = delete;

  OperationStatus add(const Member &member);
  OperationStatus update(const Member &member);
  OperationStatus removeById(const std::string &id);
  bool findById(const std::string &id, Member &output) const;
  bool copyAll(Member *output, int capacity, int &copied) const;
  int size() const;
  void clear();
};

} // namespace library_management

#endif