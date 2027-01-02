cmake_minimum_required(VERSION 3.10)
project(library_management LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Core library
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

# Main application
add_executable(library_management_app
  src/app/main.cpp
)

target_link_libraries(library_management_app
  PRIVATE library_management_core
)

# Data structure demonstrations
add_executable(singly_linked_list_demo
  examples/singly_linked_list_demo.cpp
)

target_link_libraries(singly_linked_list_demo
  PRIVATE library_management_core
)

add_executable(linked_queue_demo
  examples/linked_queue_demo.cpp
)

target_link_libraries(linked_queue_demo
  PRIVATE library_management_core
)

# Testing
enable_testing()

# Data structure tests
set(DATA_STRUCTURE_TESTS
  singly_linked_list
  linked_queue
  linked_stack
  hash_table
  binary_search_tree
  min_heap
  sorting
)

foreach(test_name IN LISTS DATA_STRUCTURE_TESTS)
  add_executable(${test_name}_test
    tests/unit/data_structures/${test_name}_test.cpp
  )

  target_link_libraries(${test_name}_test
    PRIVATE library_management_core
  )

  add_test(
    NAME ${test_name}_test
    COMMAND ${test_name}_test
  )
endforeach()

# Domain tests
add_executable(book_test
  tests/unit/domain/book_test.cpp
)

target_link_libraries(book_test
  PRIVATE library_management_core
)

add_test(NAME book_test COMMAND book_test)

add_executable(member_test
  tests/unit/domain/member_test.cpp
)

target_link_libraries(member_test
  PRIVATE library_management_core
)

add_test(NAME member_test COMMAND member_test)

# Service tests
add_executable(catalog_service_test
  tests/unit/catalog/catalog_service_test.cpp
)

target_link_libraries(catalog_service_test
  PRIVATE library_management_core
)

add_test(NAME catalog_service_test COMMAND catalog_service_test)

add_executable(report_service_test
  tests/unit/reports/report_service_test.cpp
)

target_link_libraries(report_service_test
  PRIVATE library_management_core
)

add_test(NAME report_service_test COMMAND report_service_test)

add_executable(persistence_service_test
  tests/unit/persistence/persistence_service_test.cpp
)

target_link_libraries(persistence_service_test
  PRIVATE library_management_core
)

add_test(NAME persistence_service_test COMMAND persistence_service_test)

# Integration test
add_executable(library_workflow_test
  tests/integration/library_workflow_test.cpp
)

target_link_libraries(library_workflow_test
  PRIVATE library_management_core
)

add_test(NAME library_workflow_test COMMAND library_workflow_test)

# Search benchmark
add_executable(search_benchmark
  benchmarks/search_benchmark.cpp
)

target_link_libraries(search_benchmark
  PRIVATE library_management_core
)