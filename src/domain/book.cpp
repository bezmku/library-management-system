#include "library_management/domain/book.h"

namespace library_management {
Book::Book() : totalCopies(0), availableCopies(0) {}
Book::Book(const std::string &id, const std::string &title,
           const std::string &author, const std::string &isbn,
           const std::string &category, int totalCopies, int availableCopies)
    : id(id), title(title), author(author), isbn(isbn), category(category),
      totalCopies(totalCopies), availableCopies(availableCopies) {}
const std::string &Book::getId() const { return id; }
const std::string &Book::getTitle() const { return title; }
const std::string &Book::getAuthor() const { return author; }
const std::string &Book::getIsbn() const { return isbn; }
const std::string &Book::getCategory() const { return category; }
int Book::getAvailableCopies() const { return availableCopies; }
int Book::getTotalCopies() const { return totalCopies; }

bool Book::isAvailable() const { return availableCopies > 0; }
bool Book::setCopyCounts(int total, int available) {
  if (total < 0 || available < 0 || available > total)
    return false;
  totalCopies = total;
  availableCopies = available;
  return true;
}
bool Book::checkoutCopy() {
  if (availableCopies <= 0) {
    return false;
  }
  --availableCopies;
  return true;
}
bool Book::returnCopy() {
  if (availableCopies >= totalCopies) {
    return false;
  }
  ++availableCopies;
  return true;
}
} // namespace library_management
