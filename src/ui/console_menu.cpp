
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
                output << "Edit Book selected.\n";
                break;

            case 4:
                output << "Remove Book selected.\n";
                break;

            case 5:
                output << "Add Member selected.\n";
                break;

            case 6:
                output << "Edit Member selected.\n";
                break;

            case 7:
                output << "Remove Member selected.\n";
                break;

            case 8:
                output << "Borrow Book selected.\n";
                break;

            case 9:
                output << "Return Book selected.\n";
                break;

            case 10:
                output << "Reserve Book selected.\n";
                break;

            case 11:
                output << "Cancel Reservation selected.\n";
                break;

            case 12:
                output << "View Inventory selected.\n";
                break;

            case 13:
                output << "Save Data selected.\n";
                break;

            case 14:
                output << "Load Data selected.\n";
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
