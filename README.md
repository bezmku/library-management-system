# Library Management System

A C++ Data Structures and Algorithms course project. The long-term goal is a library-management system with a console interface and a GUI that can be added later without changing the domain services.

## Project status

This repository is a project skeleton. The custom singly linked list and linked queue, plus their standalone demos, are implemented. The other files are intentionally empty placeholders so the team can work in separate modules; the full application is not ready yet.

## Run the existing demos

Requirements: CMake 3.10 or newer and a C++11-capable compiler. From the repository directory, run:

```sh
bash run_demo.sh
```

The queue demo runs by default. To run the linked-list demo:

```sh
bash run_demo.sh singly_linked_list_demo
```

The launcher configures and builds the selected demo. Generated build files stay in the ignored `build/` directory. From another working directory, pass the path to the script, for example `bash /path/to/library-management-system/run_demo.sh`.

## Five-person work division

Each person owns the files listed in their row and should avoid editing another person's module. Keep public headers as the module boundary. Before integration, use small local test doubles for dependencies; do not wait for another module's implementation. Person 5 owns final integration and the shared CMake configuration.

| Person | Owns | Deliverable |
| --- | --- | --- |
| 1 — Data structures | `include/library_management/data_structures/`, `src/data_structures/`, `tests/unit/data_structures/`, and data-structure demos | Finish the custom stack, hash table, BST, min-heap, and sorting algorithm; maintain the existing linked list and queue. No library-domain dependencies. |
| 2 — Domain and catalog | `include/library_management/domain/book.h`, `include/library_management/domain/member.h`; `src/domain/book.cpp`, `src/domain/member.cpp`; `include/library_management/repositories/book_repository.h`, `include/library_management/repositories/member_repository.h`; matching `.cpp` files in `src/repositories/`; `include/library_management/services/catalog_service.h`, `src/services/catalog_service.cpp`; `tests/unit/domain/book_test.cpp`, `tests/unit/domain/member_test.cpp`, `tests/unit/catalog/catalog_service_test.cpp` | Book/member records, CRUD, and ID/ISBN/title/author/category search. Depend on documented data-structure contracts, not another person's implementation; use a temporary index adapter in tests. |
| 3 — Circulation | `include/library_management/domain/loan.h`, `src/domain/loan.cpp`; `include/library_management/repositories/loan_repository.h`, `src/repositories/loan_repository.cpp`; `include/library_management/services/circulation_service.h`, `src/services/circulation_service.cpp`; `tests/unit/domain/loan_test.cpp`, `tests/unit/circulation/circulation_service_test.cpp` | Borrow/return, due dates, overdue/fines, reservations, and member loan history. Use the book/member repository contract and fake repositories in tests. |
| 4 — Reports and persistence | `include/library_management/services/report_service.h`, `include/library_management/services/persistence_service.h`; `src/services/report_service.cpp`, `src/services/persistence_service.cpp`; `tests/unit/reports/report_service_test.cpp`, `tests/unit/persistence/persistence_service_test.cpp`; `docs/complexity_analysis.md`, `docs/test_cases.md` | Inventory/popularity/overdue reports and save/load. Test with fixture records and a fake data provider; do not depend on console or GUI code. |
| 5 — Application and integration | `include/library_management/library.h`, `src/library.cpp`; `include/library_management/ui/console_menu.h`, `include/library_management/ui/gui_adapter.h`; `src/ui/console_menu.cpp`, `src/ui/gui_adapter.cpp`; `src/app/main.cpp`; `tests/integration/library_workflow_test.cpp`; `CMakeLists.txt` | Compose the service APIs, implement the console menu and input validation, run integration checks, and later connect a GUI adapter to the same `Library` facade. Choose a GUI framework only when that phase begins. |

### Shared interface rules

- Keep `Book`, `Member`, and `Loan` as plain domain records. Their shared fields are: book ID/title/author/ISBN/category/copy counts; member ID/name/contact; and loan ID/book ID/member ID/borrowed date/due date/return state. Use `std::time_t` for dates. Availability is derived from available copies.
- Catalog operations expose add, edit, remove, find, and search through `BookRepository`/`CatalogService`; circulation uses those public operations and does not access hash-table or tree nodes directly.
- Cross-module methods return a success/status value and use output parameters or an agreed project-owned result type. Do not expose ownership of raw internal nodes. Use raw arrays with an explicit capacity/count when a result collection is needed until the custom collection API is agreed.
- The application and any future GUI call the `Library` facade/services only. Persistence and reports consume domain records or repository query APIs, never UI code.
- Avoid circular dependencies: data structures know nothing about books; domain records know nothing about repositories; services depend on records and repository interfaces; UI depends on services.
- Before implementation, agree on public method signatures in the owning headers. A teammate can use a small fake implementation of that header while its real implementation is being written.

## DSA and code rules

- Implement every required data structure and sorting algorithm ourselves. Do not use C++ standard containers or algorithms for core logic (`std::vector`, `std::map`, `std::sort`, and similar are not allowed).
- `std::string`, raw arrays/pointers, basic types, streams, and `<ctime>` are allowed. Add no external library dependency without team agreement.
- Keep declarations in `.h` files and implementations in `.cpp` files. Use the `library_management` namespace, validate inputs, document operation complexity, and release owned memory.

## Planned project layout

```text
include/library_management/   Public data-structure, domain, repository, service, and UI headers
src/                           Matching implementations and the future application entry point
examples/                      Standalone demos for custom data structures
tests/unit/                    Unit-test placeholders organized by module
tests/integration/             End-to-end workflow test placeholder
benchmarks/                     Linear-search/hash/BST benchmark placeholder
docs/                           Complexity analysis and test-case placeholders
```

Public repository: <https://github.com/bezmku/library-management-system>