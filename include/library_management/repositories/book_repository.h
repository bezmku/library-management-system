#ifndef LIBRARY_MANAGEMENT_BOOK_REPOSITORY_H
#define LIBRARY_MANAGEMENT_BOOK_REPOSITORY_H

#include "library_management/common/operation_status.h"
#include "library_management/domain/book.h"

#include <string>

namespace library_management {

// Storage contract. Implementations own stored records, not caller objects.
class BookRepository {
public:
  virtual ~BookRepository() {}

  virtual OperationStatus add(const Book &book) = 0;
  virtual OperationStatus update(const Book &book) = 0;
  virtual OperationStatus removeById(const std::string &id) = 0;
  virtual bool findById(const std::string &id, Book &output) const = 0;
  virtual bool findByIsbn(const std::string &isbn, Book &output) const = 0;

  // Copies at most capacity records. Returns false if arguments are invalid
  // or records do not all fit; copied reports the number actually written.
  virtual bool copyAll(Book *output, int capacity, int &copied) const = 0;
  virtual int size() const = 0;
  virtual void clear() = 0;
};

class InMemoryBookRepository : public BookRepository {
private:
  Book *records;
  int recordCount;
  int recordCapacity;

  bool reserve(int capacity);

public:
  InMemoryBookRepository();
  ~InMemoryBookRepository();

  InMemoryBookRepository(const InMemoryBookRepository &) = delete;
  InMemoryBookRepository &operator=(const InMemoryBookRepository &) = delete;

  OperationStatus add(const Book &book);
  OperationStatus update(const Book &book);
  OperationStatus removeById(const std::string &id);
  bool findById(const std::string &id, Book &output) const;
  bool findByIsbn(const std::string &isbn, Book &output) const;
  bool copyAll(Book *output, int capacity, int &copied) const;
  int size() const;
  void clear();
};

} // namespace library_management

#endif