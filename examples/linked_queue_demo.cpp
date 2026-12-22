#include "../include/library_management/data_structures/linked_queue.h"

#include <iostream>
#include <string>

int main() {
  library_management::LinkedQueue reservations;
  std::string memberId;

  reservations.enqueue("M-1001");
  reservations.enqueue("M-1002");

  if (reservations.peek(memberId)) {
    std::cout << "First reservation: " << memberId << '\n';
  }

  if (reservations.dequeue(memberId)) {
    std::cout << "Served: " << memberId << '\n';
  }

  if (reservations.peek(memberId)) {
    std::cout << "Next reservation: " << memberId << '\n';
  }
  std::cout << "Queue length: " << reservations.size() << '\n';

  if (reservations.dequeue(memberId)) {
    std::cout << "Served: " << memberId << '\n';
  }

  std::cout << "Queue empty: " << (reservations.isEmpty() ? "yes" : "no")
            << '\n';
  std::cout << "Dequeue empty queue: "
            << (reservations.dequeue(memberId) ? "unexpected success"
                                                : "rejected")
            << '\n';

  return 0;
}