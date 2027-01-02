#include "library_management/library.h"
#include "library_management/repositories/book_repository.h"
#include "library_management/repositories/member_repository.h"
#include "library_management/repositories/in_memory_loan_repository.h"
#include "library_management/services/catalog_service.h"
#include "library_management/services/circulation_service.h"
#include "library_management/services/persistence_service.h"
#include "library_management/services/report_service.h"
#include "library_management/ui/console_menu.h"

#include <iostream>

using namespace library_management;

int main() {
    // Create repositories
    InMemoryBookRepository books;
    InMemoryMemberRepository members;
    InMemoryLoanRepository loans;

    // Create appliccation services
    CatalogService catalog(books, members);
    CirculationService circulation(books, members, loans);
    ReportService reports(books, loans);
    PersistenceService persistence;

    // Create the application facade
    Library library(
        catalog,
        circulation,
        reports,
        persistence,
        books,
        members,
        loans
    );

    // Start the console application
    ConsoleMenu menu(library, std::cin, std::cout);
    menu.run();

    return 0;
}