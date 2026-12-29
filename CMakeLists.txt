cmake_minimum_required(VERSION 3.10)
project(library_management LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_library(library_management_core
  src/data_structures/binary_search_tree.cpp
  src/data_structures/hash_table.cpp
  src/data_structures/linked_stack.cpp
  src/data_structures/min_heap.cpp
  src/data_structures/sorting.cpp
  src/data_structures/singly_linked_list.cpp
  src/data_structures/linked_queue.cpp
  src/domain/book.cpp
  src/domain/loan.cpp
  src/domain/member.cpp
  src/repositories/book_repository.cpp
  src/repositories/loan_repository.cpp
  src/repositories/member_repository.cpp
  src/services/catalog_service.cpp
  src/services/circulation_service.cpp
  src/services/persistence_service.cpp
  src/services/report_service.cpp
  src/library.cpp
  src/ui/console_menu.cpp
  src/ui/gui_adapter.cpp
)
target_include_directories(library_management_core
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)
target_compile_features(library_management_core PUBLIC cxx_std_11)

add_executable(singly_linked_list_demo
  examples/singly_linked_list_demo.cpp
)
target_link_libraries(singly_linked_list_demo PRIVATE library_management_core)

add_executable(linked_queue_demo
  examples/linked_queue_demo.cpp
)
target_link_libraries(linked_queue_demo PRIVATE library_management_core)

enable_testing()

add_executable(linked_stack_test
  tests/unit/data_structures/linked_stack_test.cpp
)
target_link_libraries(linked_stack_test PRIVATE library_management_core)
add_test(NAME linked_stack_test COMMAND linked_stack_test)
