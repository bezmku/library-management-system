#ifndef LIBRARY_MANAGEMENT_REPORT_SERVICE_H
#define LIBRARY_MANAGEMENT_REPORT_SERVICE_H

#include "library_management/domain/book.h"
#include "library_management/domain/loan.h"
#include "library_management/repositories/book_repository.h"
#include "library_management/repositories/loan_repository.h"

#include <ctime>

namespace library_management {

struct InventoryReport {
  int bookTitles;
  int totalCopies;
  int availableCopies;
  int checkedOutCopies;

  InventoryReport();
};

struct PopularBookReport {
  Book book;
  int checkoutCount;

  PopularBookReport();
};

class ReportService {
private:
  BookRepository &books;
  LoanRepository &loans;

public:
  ReportService(BookRepository &books, LoanRepository &loans);

  bool getInventory(InventoryReport &output) const;

  // Results are ordered by checkout count descending, then title ascending.
  // Returns false if output capacity is insufficient; copied is the number
  // of entries written. Counts include returned and active loans.
  bool copyMostPopularBooks(PopularBookReport *output, int capacity,
                            int &copied) const;

  bool copyOverdueLoans(std::time_t asOf, Loan *output, int capacity,
                        int &copied) const;
};

} // namespace library_management

#endif