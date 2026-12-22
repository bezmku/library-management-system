#include "library_management/data_structures/singly_linked_list.h"

#include <iostream>
#include <string>

int main() {
  library_management::SinglyLinkedList books;

  books.append("The Hobbit");
  books.append("Dune");
  books.prepend("Pride and Prejudice");
  books.insertAt(2, "1984");

  std::cout << "Books: ";
  books.print(std::cout);
  std::cout << "Count: " << books.size() << '\n';
  std::cout << "Contains Dune: " << (books.contains("Dune") ? "yes" : "no")
            << '\n';

  std::string book;
  if (books.getAt(2, book)) {
    std::cout << "At index 2: " << book << '\n';
  }

  books.removeAt(1);
  std::cout << "After removing index 1: ";
  books.print(std::cout);

  return 0;
}
