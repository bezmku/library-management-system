#ifndef LIBRARY_MANAGEMENT_LOAN_REPOSITORY_H
#define LIBRARY_MANAGEMENT_LOAN_REPOSITORY_H

#include "library_management/common/operation_status.h"
#include "library_management/domain/loan.h"

#include <string>

namespace library_management {

// Storage contract. Returned loans remain stored as borrowing history.
class LoanRepository {
public:
  virtual ~LoanRepository() {}

  virtual OperationStatus add(const Loan &loan) = 0;
  virtual OperationStatus update(const Loan &loan) = 0;
  virtual bool findById(const std::string &id, Loan &output) const = 0;

  // Copies loans belonging to one member into a caller-owned array.
  // Returns false if arguments are invalid or capacity is insufficient.
  virtual bool copyByMemberId(const std::string &memberId, Loan *output,
                              int capacity, int &copied) const = 0;

  // Copies all loans; copied reports the number actually written.
  virtual bool copyAll(Loan *output, int capacity, int &copied) const = 0;
  virtual int size() const = 0;
  virtual void clear() = 0;
};

} // namespace library_management

#endif