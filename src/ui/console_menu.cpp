
#include "library_management/ui/console_menu.h"

#include <iostream>
#include <stdexcept>
#include <cctype>

namespace library_management {

// Constructor
ConsoleMenu::ConsoleMenu(
    Library &library,
    std::istream &input,
    std::ostream &output
)
    : library(library),
      input(input),
      output(output)
{
}

// Reads a complete line from the user
bool ConsoleMenu::readLine(
    const std::string &prompt,
    std::string &value
)
{
    output << prompt;
    return static_cast<bool>(std::getline(input, value));
}

// Reads and validates an integer
bool ConsoleMenu::readInteger(
    const std::string &prompt,
    int minimum,
    int maximum,
    int &value
)
{
    std::string line;

    while (true) {
        if (!readLine(prompt, line)) {
            return false;
        }

        try {
            std::size_t position = 0;
            int number = std::stoi(line, &position);

            while (position < line.size() &&
                   std::isspace(static_cast<unsigned char>(line[position]))) {
                position++;
            }

            if (position != line.size()) {
                output << "Invalid input. Enter an integer.\n";
                continue;
            }

            if (number < minimum || number > maximum) {
                output << "Enter a number between "
                       << minimum << " and " << maximum << ".\n";
                continue;
            }

            value = number;
            return true;
        }
        catch (const std::invalid_argument &) {
            output << "Invalid input. Enter an integer.\n";
        }
        catch (const std::out_of_range &) {
            output << "Number is too large or too small.\n";
        }
    }
}

// Displays the main menu
void ConsoleMenu::showMainMenu() const
{
    output << "\n========== LIBRARY MANAGEMENT SYSTEM ==========\n";
    output << "1. Add Book\n";
    output << "2. Search Book\n";
    output << "3. Edit Book\n";
    output << "4. Remove Book\n";
    output << "5. Add Member\n";
    output << "6. Edit Member\n";
    output << "7. Remove Member\n";
    output << "8. Borrow Book\n";
    output << "9. Return Book\n";
    output << "10. Reserve Book\n";
    output << "11. Cancel Reservation\n";
    output << "12. View Inventory\n";
    output << "13. Save Data\n";
    output << "14. Load Data\n";
    output << "0. Exit\n";
    output << "Enter your choice: ";
}

// Main menu loop
void ConsoleMenu::run()
{
    int choice;

    while (true) {
        showMainMenu();

        if (!readInteger("", 0, 14, choice)) {
            output << "\nInput ended. Exiting menu.\n";
            return;
        }

        if (choice == 0) {
            output << "Exiting Library Management System.\n";
            return;
        }

        switch (choice) {
            case 1:
                addBook();
                break;

            case 2:
                searchBook();
                break;

            case 3:
                editBook();
                break;

            case 4:
                removeBook();
                break;

            case 5:
                addMember();
                break;

            case 6:
                editMember();
                break;

            case 7:
                removeMember();
                break;

            case 8:
                borrowBook();
                break;

            case 9:
                returnBook();
                break;

            case 10:
                reserveBook();
                break;

            case 11:
                cancelReservation();
                break;

            case 12:
                viewInventory();
                break;

            case 13:
                saveData();
                break;

            case 14:
                loadData();
                break;
        }
    }
}

// Adds a new book
void ConsoleMenu::addBook()
{
    std::string id;
    std::string title;
    std::string author;
    std::string isbn;
    std::string category;

    int totalCopies;

    if (!readLine("Enter book ID: ", id)) return;
    if (!readLine("Enter title: ", title)) return;
    if (!readLine("Enter author: ", author)) return;
    if (!readLine("Enter ISBN: ", isbn)) return;
    if (!readLine("Enter category: ", category)) return;

    if (!readInteger("Enter total copies: ", 1, 100000, totalCopies)) {
        return;
    }

    Book book(
        id,
        title,
        author,
        isbn,
        category,
        totalCopies,
        totalCopies
    );

    OperationStatus status = library.addBook(book);
    output << statusMessage(status) << '\n';
}


void ConsoleMenu::editBook()
{
    std::string id;

    if (!readLine("Enter book ID: ", id)) {
        return;
    }

    Book book;

    if (!library.findBookById(id, book)) {
        output << "Book not found.\n";
        return;
    }

    output << "\nCurrent book information:\n";
    displayBook(book);

    std::string title;
    std::string author;
    std::string isbn;
    std::string category;
    int totalCopies;

    if (!readLine("Enter new title: ", title)) return;
    if (!readLine("Enter new author: ", author)) return;
    if (!readLine("Enter new ISBN: ", isbn)) return;
    if (!readLine("Enter new category: ", category)) return;

    if (!readInteger("Enter new total copies: ", 1, 100000, totalCopies)) {
        return;
    }

    int availableCopies = book.getAvailableCopies();

    if (totalCopies < book.getTotalCopies() - availableCopies) {
        output << "Cannot reduce total copies below the number currently borrowed.\n";
        return;
    }

    Book updatedBook(
        id,
        title,
        author,
        isbn,
        category,
        totalCopies,
        availableCopies
    );

    OperationStatus status = library.editBook(updatedBook);

    output << statusMessage(status) << '\n';
}

void ConsoleMenu::removeBook()
{
    std::string id;

    if (!readLine("Enter book ID: ", id)) {
        return;
    }

    Book book;

    if (!library.findBookById(id, book)) {
        output << "Book not found.\n";
        return;
    }

    output << "\nBook to be removed:\n";
    displayBook(book);

    std::string confirmation;

    if (!readLine("Are you sure you want to remove this book? (yes/no): ",
                  confirmation)) {
        return;
    }

    if (confirmation != "yes") {
        output << "Removal cancelled.\n";
        return;
    }

    OperationStatus status = library.removeBook(id);

    output << statusMessage(status) << '\n';
}

void ConsoleMenu::addMember()
{
    std::string id;
    std::string name;
    std::string contact;

    if (!readLine("Enter member ID: ", id)) {
        return;
    }

    if (!readLine("Enter member name: ", name)) {
        return;
    }

    if (!readLine("Enter member contact: ", contact)) {
        return;
    }

    Member member(id, name, contact);

    OperationStatus status = library.addMember(member);

    output << statusMessage(status) << '\n';
}




 void ConsoleMenu::editMember()
{
    std::string id;
    std::string name;
    std::string contact;

    if (!readLine("Enter member ID: ", id)) {
        return;
    }

    if (!readLine("Enter new name: ", name)) {
        return;
    }

    if (!readLine("Enter new contact: ", contact)) {
        return;
    }

    Member updatedMember(id, name, contact);

    OperationStatus status = library.editMember(updatedMember);

    output << statusMessage(status) << '\n';
}

void ConsoleMenu::removeMember()
{
    std::string id;

    if (!readLine("Enter member ID: ", id)) {
        return;
    }

    std::string confirmation;

    if (!readLine("Are you sure you want to remove this member? (yes/no): ",
                  confirmation)) {
        return;
    }

    if (confirmation != "yes") {
        output << "Removal cancelled.\n";
        return;
    }

    OperationStatus status = library.removeMember(id);

    output << statusMessage(status) << '\n';
}

void ConsoleMenu::borrowBook()
{
    std::string loanId;
    std::string bookId;
    std::string memberId;
    int dueDays;

    if (!readLine("Enter loan ID: ", loanId)) return;
    if (!readLine("Enter book ID: ", bookId)) return;
    if (!readLine("Enter member ID: ", memberId)) return;

    if (!readInteger("Due in how many days? ", 1, 365, dueDays)) {
        return;
    }

    std::time_t borrowedAt = std::time(nullptr);

    std::time_t dueAt =
        borrowedAt + static_cast<std::time_t>(dueDays) * 24 * 60 * 60;

    OperationStatus status = library.borrowBook(
        loanId,
        bookId,
        memberId,
        borrowedAt,
        dueAt
    );

    output << statusMessage(status) << '\n';
}

void ConsoleMenu::returnBook()
{
    std::string loanId;

    if (!readLine("Enter loan ID: ", loanId)) {
        return;
    }

    std::time_t returnedAt = std::time(nullptr);

    OperationStatus status = library.returnBook(
        loanId,
        returnedAt
    );

    output << statusMessage(status) << '\n';
}

void ConsoleMenu::reserveBook()
{
    std::string bookId;
    std::string memberId;

    if (!readLine("Enter book ID: ", bookId)) {
        return;
    }

    if (!readLine("Enter member ID: ", memberId)) {
        return;
    }

    OperationStatus status = library.reserveBook(bookId, memberId);

    output << statusMessage(status) << '\n';
}

void ConsoleMenu::cancelReservation()
{
    std::string bookId;
    std::string memberId;

    if (!readLine("Enter book ID: ", bookId)) {
        return;
    }

    if (!readLine("Enter member ID: ", memberId)) {
        return;
    }

    OperationStatus status = library.cancelReservation(bookId, memberId);

    output << statusMessage(status) << '\n';
}


void ConsoleMenu::viewInventory()
{
    InventoryReport report;

    if (!library.getInventory(report)) {
        output << "Unable to retrieve inventory report.\n";
        return;
    }

    output << "\n========== INVENTORY REPORT ==========\n";
    output << "Book titles:       " << report.bookTitles << '\n';
    output << "Total copies:      " << report.totalCopies << '\n';
    output << "Available copies:  " << report.availableCopies << '\n';
    output << "Checked out copies:" << report.checkedOutCopies << '\n';
    output << "======================================\n";
}

void ConsoleMenu::saveData()
{
    std::string filePath;

    if (!readLine("Enter file path to save data: ", filePath)) {
        return;
    }

    if (library.save(filePath)) {
        output << "Data saved successfully.\n";
    } else {
        output << "Failed to save data.\n";
    }
}

void ConsoleMenu::loadData()
{
    std::string filePath;

    if (!readLine("Enter file path to load data: ", filePath)) {
        return;
    }

    if (library.load(filePath)) {
        output << "Data loaded successfully.\n";
    } else {
        output << "Failed to load data.\n";
    }
}



// Displays a book's details
void ConsoleMenu::displayBook(const Book &book) const
{
    output << "\n---------- BOOK DETAILS ----------\n";
    output << "ID: " << book.getId() << '\n';
    output << "Title: " << book.getTitle() << '\n';
    output << "Author: " << book.getAuthor() << '\n';
    output << "ISBN: " << book.getIsbn() << '\n';
    output << "Category: " << book.getCategory() << '\n';
    output << "Total copies: " << book.getTotalCopies() << '\n';
    output << "Available copies: " << book.getAvailableCopies() << '\n';
}

// Converts operation status into a readable message
std::string ConsoleMenu::statusMessage(OperationStatus status) const
{
    switch (status) {
        case OperationStatus::success:
            return "Operation completed successfully.";

        case OperationStatus::invalidInput:
            return "Invalid input.";

        case OperationStatus::alreadyExists:
            return "This record already exists.";

        case OperationStatus::notFound:
            return "Record not found.";

        case OperationStatus::unavailable:
            return "The requested book is unavailable.";

        case OperationStatus::alreadyReturned:
            return "This book has already been returned.";

        case OperationStatus::hasActiveLoans:
            return "This member has active loans.";

        case OperationStatus::reservationNotFound:
            return "Reservation not found.";

        case OperationStatus::capacityExceeded:
            return "Storage capacity exceeded.";

        case OperationStatus::storageError:
            return "A storage error occurred.";
    }

    return "Unknown operation result.";
}

// Searches for books
void ConsoleMenu::searchBook()
{
    int choice;

    output << "\n========== SEARCH BOOK ==========\n";
    output << "1. Search by ID\n";
    output << "2. Search by ISBN\n";
    output << "3. Search by Title\n";
    output << "4. Search by Author\n";
    output << "5. Search by Category\n";
    output << "0. Back\n";

    if (!readInteger("Enter choice: ", 0, 5, choice)) {
        return;
    }

    if (choice == 0) {
        return;
    }

    std::string searchValue;

    if (choice == 1) {
        if (!readLine("Enter book ID: ", searchValue)) return;
    }
    else if (choice == 2) {
        if (!readLine("Enter ISBN: ", searchValue)) return;
    }
    else if (choice == 3) {
        if (!readLine("Enter book title: ", searchValue)) return;
    }
    else if (choice == 4) {
        if (!readLine("Enter author name: ", searchValue)) return;
    }
    else if (choice == 5) {
        if (!readLine("Enter book category: ", searchValue)) return;
    }

    // Single-book searches
    if (choice == 1 || choice == 2) {
        Book book;
        bool found = false;

        if (choice == 1) {
            found = library.findBookById(searchValue, book);
        }
        else {
            found = library.findBookByIsbn(searchValue, book);
        }

        if (found) {
            displayBook(book);
        }
        else {
            output << "Book not found.\n";
        }

        return;
    }

    // Multiple-book searches
    Book results[100];
    int resultCount = 0;
    bool found = false;

    if (choice == 3) {
        found = library.findBooksByTitle(
            searchValue, results, 100, resultCount
        );
    }
    else if (choice == 4) {
        found = library.findBooksByAuthor(
            searchValue, results, 100, resultCount
        );
    }
    else if (choice == 5) {
        found = library.findBooksByCategory(
            searchValue, results, 100, resultCount
        );
    }

    if (!found) {
        output << "Search failed. Output capacity may be insufficient.\n";
    }
    else if (resultCount == 0) {
        output << "No matching books found.\n";
    }
    else {
        output << "\nFound " << resultCount << " book(s):\n";

        for (int i = 0; i < resultCount; i++) {
            displayBook(results[i]);
        }
    }
}

} // namespace library_management
