#ifndef LIBRARY_MANAGEMENT_DOMAIN_LOAN_H
#define LIBRARY_MANAGEMENT_DOMAIN_LOAN_H

#include <ctime>
#include <string>

namespace library_management {

class Loan {
private:
  std::string id;
  std::string bookId;
  std::string memberId;
  std::time_t borrowedAt;
  std::time_t dueAt;
  std::time_t returnedAt;
  bool returned;

public:
  Loan();
  Loan(const std::string &id, const std::string &bookId,
       const std::string &memberId, std::time_t borrowedAt,
       std::time_t dueAt);

  const std::string &getId() const;
  const std::string &getBookId() const;
  const std::string &getMemberId() const;
  std::time_t getBorrowedAt() const;
  std::time_t getDueAt() const;
  std::time_t getReturnedAt() const;
  bool isReturned() const;

  // Marks the loan returned once; false when already returned or the date is
  // earlier than the borrowing date.
  bool markReturned(std::time_t returnedAt);

  // O(1): true only for an unreturned loan strictly past its due time.
  bool isOverdue(std::time_t asOf) const;
};

} // namespace library_management

#endif