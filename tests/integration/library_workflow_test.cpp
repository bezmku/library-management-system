
#include "library_management/library.h"
#include "library_management/repositories/in_memory_loan_repository.h"

#include <cassert>
#include <cstdio>
#include <ctime>

using namespace library_management;

int main() {
    // 1. Create repositories
    InMemoryBookRepository books;
    InMemoryMemberRepository members;
    InMemoryLoanRepository loans;

    // 2. Create services
    CatalogService catalog(books, members);
    CirculationService circulation(books, members, loans);
    ReportService reports(books, loans);
    PersistenceService persistence;

    // 3. Create the Library facade
    Library library(
        catalog,
        circulation,
        reports,
        persistence,
        books,
        members,
        loans
    );

    // 4. Add a book and a member
    Book book(
        "B001",
        "Introduction to Algorithms",
        "Thomas H. Cormen",
        "9780262046305",
        "Computer Science",
        2,
        2
    );

    Member member(
        "M001",
        "Abebe Kebede",
        "0912345678"
    );

    assert(library.addBook(book) == OperationStatus::success);
    assert(library.addMember(member) == OperationStatus::success);

    // 5. Borrow the book
    const std::time_t borrowedAt = 100000;
    const std::time_t dueAt = borrowedAt + 14 * 24 * 60 * 60;

    assert(
        library.borrowBook(
            "L001",
            "B001",
            "M001",
            borrowedAt,
            dueAt
        ) == OperationStatus::success
    );

    // 6. Check inventory after borrowing
    InventoryReport inventory;

    assert(library.getInventory(inventory));
    assert(inventory.bookTitles == 1);
    assert(inventory.totalCopies == 2);
    assert(inventory.availableCopies == 1);
    assert(inventory.checkedOutCopies == 1);

    // 7. Return the borrowed book
    assert(
        library.returnBook("L001", dueAt - 1000)
        == OperationStatus::success
    );

    assert(library.getInventory(inventory));
    assert(inventory.availableCopies == 2);
    assert(inventory.checkedOutCopies == 0);

    // 8. Check member borrowing history
    Loan history[10];
    int historyCount = 0;

    assert(
        library.copyMemberHistory(
            "M001",
            history,
            10,
            historyCount
        )
    );

    assert(historyCount == 1);
    assert(history[0].getId() == "L001");
    assert(history[0].isReturned());

    // 9. Save the library data
    const char *filePath = "/tmp/library_workflow_test_data.txt";

    assert(library.save(filePath));

    // 10. Clear repositories and restore saved data
    books.clear();
    members.clear();
    loans.clear();

    assert(library.load(filePath));

    // 11. Verify restored data
    Book restoredBook;
    Member restoredMember;

    assert(library.findBookById("B001", restoredBook));
    assert(restoredBook.getTitle() == "Introduction to Algorithms");

    assert(members.findById("M001", restoredMember));
    assert(restoredMember.getName() == "Abebe Kebede");

    assert(library.getInventory(inventory));
    assert(inventory.bookTitles == 1);
    assert(inventory.totalCopies == 2);
    assert(inventory.availableCopies == 2);
    assert(inventory.checkedOutCopies == 0);

    // Remove temporary test data
    std::remove(filePath);

    return 0;
}
