#ifndef LIBRARY_MANAGEMENT_DOMAIN_BOOK_H
#define LIBRARY_MANAGEMENT_DOMAIN_BOOK_H

#include <string>

namespace library_management {

class Book {
private:
  std::string id;
  std::string title;
  std::string author;
  std::string isbn;
  std::string category;
  int totalCopies;
  int availableCopies;

public:
  Book();
  Book(const std::string &id, const std::string &title,
       const std::string &author, const std::string &isbn,
       const std::string &category, int totalCopies, int availableCopies);

  const std::string &getId() const;
  const std::string &getTitle() const;
  const std::string &getAuthor() const;
  const std::string &getIsbn() const;
  const std::string &getCategory() const;
  int getTotalCopies() const;
  int getAvailableCopies() const;

  // Availability is derived from copy counts rather than stored separately.
  bool isAvailable() const;

  // Valid only when 0 <= available <= total; otherwise leaves the book intact.
  bool setCopyCounts(int total, int available);

  // Decrements available copies; returns false when no copy is available.
  bool checkoutCopy();

  // Increments available copies; returns false if all copies are already in.
  bool returnCopy();
};

} // namespace library_management

#endif