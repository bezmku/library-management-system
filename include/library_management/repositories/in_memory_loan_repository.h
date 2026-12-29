#ifndef LIBRARY_MANAGEMENT_IN_MEMORY_LOAN_REPOSITORY_H
#define LIBRARY_MANAGEMENT_IN_MEMORY_LOAN_REPOSITORY_H

#include "library_management/repositories/loan_repository.h"

namespace library_management {

// Array-backed LoanRepository with no external dependencies. Lookups are
// O(n); the array doubles in capacity when full.
class InMemoryLoanRepository : public LoanRepository {
private:
  Loan *items;
  int itemCount;
  int itemCapacity;

  InMemoryLoanRepository(const InMemoryLoanRepository &) = delete;
  InMemoryLoanRepository &operator=(const InMemoryLoanRepository &) = delete;

  // O(n): index of the loan with this ID, or -1.
  int indexOf(const std::string &id) const;

  // Grows the array to hold at least required loans; false on allocation failure.
  bool ensureCapacity(int required);

public:
  InMemoryLoanRepository();
  ~InMemoryLoanRepository() override;

  OperationStatus add(const Loan &loan) override;
  OperationStatus update(const Loan &loan) override;
  bool findById(const std::string &id, Loan &output) const override;
  bool copyByMemberId(const std::string &memberId, Loan *output, int capacity,
                      int &copied) const override;
  bool copyAll(Loan *output, int capacity, int &copied) const override;
  int size() const override;
  void clear() override;
};

} // namespace library_management

#endif
