#ifndef LIBRARY_MANAGEMENT_CIRCULATION_SERVICE_H
#define LIBRARY_MANAGEMENT_CIRCULATION_SERVICE_H

#include "library_management/common/operation_status.h"
#include "library_management/data_structures/linked_queue.h"
#include "library_management/domain/loan.h"
#include "library_management/repositories/book_repository.h"
#include "library_management/repositories/loan_repository.h"
#include "library_management/repositories/member_repository.h"

#include <ctime>
#include <string>

namespace library_management {

class CirculationService {
private:
  BookRepository &books;
  MemberRepository &members;
  LoanRepository &loans;
  // Pending reservations across all books, stored as "bookId|memberId" in
  // arrival order. Read-only operations rotate the queue and restore its
  // order, which is why this member is mutable.
  mutable LinkedQueue reservations;

public:
  CirculationService(BookRepository &books, MemberRepository &members,
                     LoanRepository &loans);

  // loanId is supplied by the caller; dueAt must be later than borrowedAt.
  OperationStatus borrowBook(const std::string &loanId,
                             const std::string &bookId,
                             const std::string &memberId,
                             std::time_t borrowedAt, std::time_t dueAt);
  OperationStatus returnBook(const std::string &loanId,
                             std::time_t returnedAt);

  // Reservations are FIFO per book. Duplicate reservations by one member
  // should be rejected by the implementation.
  OperationStatus reserveBook(const std::string &bookId,
                              const std::string &memberId);
  OperationStatus cancelReservation(const std::string &bookId,
                                    const std::string &memberId);
  OperationStatus serveNextReservation(const std::string &bookId,
                                       std::string &memberId);
  bool copyReservations(const std::string &bookId, std::string *output,
                        int capacity, int &copied) const;

  bool copyMemberHistory(const std::string &memberId, Loan *output,
                         int capacity, int &copied) const;
  bool copyOverdueLoans(std::time_t asOf, Loan *output, int capacity,
                        int &copied) const;

  // Calculates overdue fine using whole overdue days and a non-negative rate.
  bool calculateFine(const std::string &loanId, std::time_t asOf,
                     double dailyRate, double &fine) const;
};

} // namespace library_management

#endif