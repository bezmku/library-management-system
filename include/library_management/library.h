
#ifndef LIBRARY_MANAGEMENT_LIBRARY_H
#define LIBRARY_MANAGEMENT_LIBRARY_H

#include "library_management/common/operation_status.h"
#include "library_management/domain/book.h"
#include "library_management/domain/loan.h"
#include "library_management/domain/member.h"

#include "library_management/repositories/book_repository.h"
#include "library_management/repositories/member_repository.h"
#include "library_management/repositories/loan_repository.h"

#include "library_management/services/catalog_service.h"
#include "library_management/services/circulation_service.h"
#include "library_management/services/persistence_service.h"
#include "library_management/services/report_service.h"

#include <ctime>
#include <string>

namespace library_management {

class Library {
private:
  CatalogService &catalog;
  CirculationService &circulation;
  ReportService &reports;
  PersistenceService &persistence;

  BookRepository &bookRepository;
  MemberRepository &memberRepository;
  LoanRepository &loanRepository;

public:
  Library(CatalogService &catalog,
          CirculationService &circulation,
          ReportService &reports,
          PersistenceService &persistence,
          BookRepository &books,
          MemberRepository &members,
          LoanRepository &loans);

  OperationStatus addBook(const Book &book);
  OperationStatus editBook(const Book &book);
  OperationStatus removeBook(const std::string &bookId);

  bool findBookById(const std::string &bookId, Book &output) const;
  bool findBookByIsbn(const std::string &isbn, Book &output) const;

  bool findBooksByTitle(const std::string &title, Book *output,
                        int capacity, int &resultCount) const;
  bool findBooksByAuthor(const std::string &author, Book *output,
                         int capacity, int &resultCount) const;
  bool findBooksByCategory(const std::string &category, Book *output,
                           int capacity, int &resultCount) const;

  OperationStatus addMember(const Member &member);
  OperationStatus editMember(const Member &member);
  OperationStatus removeMember(const std::string &memberId);

  OperationStatus borrowBook(const std::string &loanId,
                             const std::string &bookId,
                             const std::string &memberId,
                             std::time_t borrowedAt,
                             std::time_t dueAt);

  OperationStatus returnBook(const std::string &loanId,
                             std::time_t returnedAt);

  OperationStatus reserveBook(const std::string &bookId,
                              const std::string &memberId);

  OperationStatus cancelReservation(const std::string &bookId,
                                    const std::string &memberId);

  bool copyMemberHistory(const std::string &memberId, Loan *output,
                         int capacity, int &copied) const;

  bool copyOverdueLoans(std::time_t asOf, Loan *output,
                        int capacity, int &copied) const;

  bool calculateFine(const std::string &loanId, std::time_t asOf,
                     double dailyRate, double &fine) const;

  bool getInventory(InventoryReport &output) const;

  bool copyMostPopularBooks(PopularBookReport *output, int capacity,
                            int &copied) const;

  bool save(const std::string &filePath) const;
  bool load(const std::string &filePath);
};

} // namespace library_management

#endif
