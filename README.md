# Library Management System

A C++ Data Structures and Algorithms (DSA) course project for managing a library's books, members, loans, returns, reservations, overdue fines, and reports. The application is being designed in separate layers: a reusable core, a console interface, and a future GUI that can use the same core without tying business logic to a particular screen or operating system.

## Project status

This repository is a team-ready project scaffold, not a finished application. The custom singly linked list and linked queue and their demo programs are implemented. Most other source, header, and test files are placeholders intended for the team assignments below. At present, the runnable programs are the two data-structure demos.

## Clone the repository

Clone it to any directory you choose; the scripts find the project folder from their own locations, so no developer-specific path is required:

```sh
git clone https://github.com/bezmku/library-management-system.git
cd library-management-system
```

## Run a demo

You need CMake 3.10 or newer and a C++11-capable compiler. On Windows, install a C++ toolchain such as Visual Studio Build Tools (including the C++ workload) or MinGW, and make sure CMake can find it.

### Linux and macOS

From the repository folder, run the queue demo (the default):

```sh
bash ./run_demo.sh
```

Run the linked-list demo instead:

```sh
bash ./run_demo.sh singly_linked_list_demo
```

You can also pass the script's path from another working directory, for example `bash "/path/to/library-management-system/run_demo.sh"`.

### Windows PowerShell

From the repository folder, run the queue demo:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File ".\run_demo.ps1"
```

Run the linked-list demo instead:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File ".\run_demo.ps1" -Demo singly_linked_list_demo
```

If the repository is in a different folder, pass that script's full path, for example `powershell -NoProfile -ExecutionPolicy Bypass -File "D:\Projects\library-management-system\run_demo.ps1"`. The execution-policy option applies to this PowerShell process only; it does not change the computer's policy. Paths containing spaces are supported.

Both launchers configure and build the selected demo with CMake, then run it. Generated files go into the repository's ignored `build/` directory. If CMake reports that it cannot find a compiler, install/configure a C++ toolchain for your operating system before retrying.

## Five-person work division

The assignments below name one owner for each area and its tests, to reduce conflicts and let everyone work against public headers or local test doubles instead of waiting for another person's implementation. The scope is balanced across independent DSA, catalog, circulation, reports/persistence, and application work. Ask the team before changing another person's owned files; coordinate interface changes before merging.

| Member | Owns | Main deliverable |
| --- | --- | --- |
| **1 — Absariw Mesafint** (`UGR/0742/17`) | All files under `include/library_management/data_structures/`, `src/data_structures/`, `tests/unit/data_structures/`; `examples/`; `benchmarks/search_benchmark.cpp` | Complete, test, and demonstrate the custom linked list, queue, stack, hash table, BST, min-heap, and sorting algorithm. Build the linear-search vs. hash-table vs. BST benchmark. This work has no dependency on library-domain classes. |
| **2 — Beza Mitiku** (`UGR/5114/17`) | `include/library_management/domain/book.h`, `include/library_management/domain/member.h`; `src/domain/book.cpp`, `src/domain/member.cpp`; book/member repository headers and sources; catalog service header/source; book/member/catalog unit tests | Define book/member records, catalog CRUD, and search by ID, ISBN, title, author, and category. Use the agreed public data-structure contracts; make local test doubles for indexes if those implementations are not ready. |
| **3 — Dagmawi Zelealem** (`UGR/0077/17`) | Loan domain header/source; loan repository header/source; circulation service header/source; loan and circulation unit tests | Implement borrowing, returns, due dates, overdue/fine calculations, reservations, and member loan history. Test against the book/member repository interfaces using fakes so catalog implementation timing does not block this work. |
| **4 — Fikiretsion Tasew** (`UGR/8585/17`) | Report and persistence service headers/sources; report and persistence unit tests; `docs/complexity_analysis.md`, `docs/test_cases.md` | Implement inventory/popularity/overdue reports and file save/load; document complexity and test cases. Work with fixture records or a small fake data provider and do not depend on the UI. |
| **5 — Gebremariam Godad** (`UGR/2596/17`) | `include/library_management/library.h`, `src/library.cpp`; UI headers/sources; `src/app/main.cpp`; `tests/integration/library_workflow_test.cpp`; `CMakeLists.txt` | Integrate the completed public APIs behind the `Library` facade, build the console menu and input validation, and run workflow tests. Keep the GUI adapter framework-neutral until the GUI phase is agreed. Coordinate integration rather than reimplementing another member's module. |

### How to work independently

- Agree on function signatures in each public `.h` file first. The owner of a module implements its `.cpp` and tests without changing another module's internals.
- Use fake repositories, fixture records, or small local test doubles when another module is unfinished; replace them with the real implementation during integration.
- Keep dependencies one-way: data structures do not know about library records; domain records do not know about repositories; services use records and repository APIs; the console and future GUI call the `Library` facade/services.
- Do not expose internal node pointers or ownership across modules. Avoid standard-library containers/algorithms for core DSA logic; use the team's own structures and the agreed raw-array/output-parameter conventions.
- Member 5 coordinates final integration and `CMakeLists.txt`; each feature owner supplies their sources and tests rather than directly editing another member's implementation.

## File-by-file guide

Files marked as placeholders are intentionally empty until their owner implements them. A header declares a module's public types and operations; its matching source file will contain the implementation.

### Project and run files

| File | Purpose |
| --- | --- |
| `.gitignore` | Excludes generated CMake/build output and common local editor/build artifacts from Git. |
| `CMakeLists.txt` | Defines the C++ project, reusable core library, include paths, and demo build targets. |
| `README.md` | Project overview, setup/run instructions, team ownership, and file guide. |
| `run_demo.sh` | Configures, builds, and runs a selected demo on Linux/macOS; determines its project path from the script location. |
| `run_demo.ps1` | Windows PowerShell equivalent of the demo launcher; supports paths outside a fixed developer directory. |

### Public headers (`include/library_management/`)

| File | Purpose |
| --- | --- |
| `data_structures/singly_linked_list.h` | Public operations for the custom singly linked list. |
| `data_structures/linked_queue.h` | Public operations for the custom FIFO linked queue. |
| `data_structures/linked_stack.h` | Contract for the custom LIFO stack. |
| `data_structures/hash_table.h` | Contract for a custom hash table with collision handling. |
| `data_structures/binary_search_tree.h` | Contract for a custom BST used for ordered lookup/listing. |
| `data_structures/min_heap.h` | Contract for a custom min-heap ordered by due date. |
| `data_structures/sorting.h` | Public declaration(s) for the project's own sorting algorithm. |
| `domain/book.h` | Book data model and its basic operations. |
| `domain/member.h` | Member data model and its basic operations. |
| `domain/loan.h` | Loan data model, including borrower/book IDs and loan dates/state. |
| `repositories/book_repository.h` | Book storage and lookup interface, separated from services and UI. |
| `repositories/member_repository.h` | Member storage and lookup interface. |
| `repositories/loan_repository.h` | Loan storage and lookup interface. |
| `services/catalog_service.h` | Book/member catalog operations and book search interface. |
| `services/circulation_service.h` | Borrow, return, reservation, overdue, fine, and loan-history operations. |
| `services/report_service.h` | Inventory, popular-books, and overdue-report interface. |
| `services/persistence_service.h` | File save/load interface for library data. |
| `library.h` | Application-facing facade that will connect the core services without exposing implementation details. |
| `ui/console_menu.h` | Console interaction and input-validation interface. |
| `ui/gui_adapter.h` | Framework-neutral boundary for a future GUI to call the same application functionality. |

### Implementations and examples

| File | Purpose |
| --- | --- |
| `src/data_structures/singly_linked_list.cpp` | Implementation of the custom singly linked list. |
| `src/data_structures/linked_queue.cpp` | Implementation of the custom linked FIFO queue. |
| `src/data_structures/linked_stack.cpp` | Implementation placeholder for the custom stack. |
| `src/data_structures/hash_table.cpp` | Implementation placeholder for the custom hash table. |
| `src/data_structures/binary_search_tree.cpp` | Implementation placeholder for the custom BST. |
| `src/data_structures/min_heap.cpp` | Implementation placeholder for the custom min-heap. |
| `src/data_structures/sorting.cpp` | Implementation placeholder for the project's sorting algorithm. |
| `src/domain/book.cpp` | Book model implementation. |
| `src/domain/member.cpp` | Member model implementation. |
| `src/domain/loan.cpp` | Loan model implementation. |
| `src/repositories/book_repository.cpp` | Book storage/index implementation. |
| `src/repositories/member_repository.cpp` | Member storage/index implementation. |
| `src/repositories/loan_repository.cpp` | Loan storage implementation. |
| `src/services/catalog_service.cpp` | Catalog CRUD and search implementation. |
| `src/services/circulation_service.cpp` | Circulation workflow implementation. |
| `src/services/report_service.cpp` | Library report implementation. |
| `src/services/persistence_service.cpp` | File serialization and loading implementation. |
| `src/library.cpp` | Implementation of the application-facing `Library` facade. |
| `src/ui/console_menu.cpp` | Console menu and validated input implementation. |
| `src/ui/gui_adapter.cpp` | Framework-neutral GUI adapter implementation placeholder. |
| `src/app/main.cpp` | Planned application entry point that starts the console application. |
| `examples/singly_linked_list_demo.cpp` | Small standalone program demonstrating linked-list operations. |
| `examples/linked_queue_demo.cpp` | Small standalone program demonstrating FIFO queue operations. |

### Tests, benchmark, and design documents

| File | Purpose |
| --- | --- |
| `tests/unit/data_structures/singly_linked_list_test.cpp` | Unit-test location for list operations and edge cases. |
| `tests/unit/data_structures/linked_queue_test.cpp` | Unit-test location for queue order and empty-queue behavior. |
| `tests/unit/data_structures/linked_stack_test.cpp` | Unit-test location for stack behavior and empty-stack cases. |
| `tests/unit/data_structures/hash_table_test.cpp` | Unit-test location for hashing, collisions, lookup, and removal. |
| `tests/unit/data_structures/binary_search_tree_test.cpp` | Unit-test location for ordered insertion, lookup, and traversal. |
| `tests/unit/data_structures/min_heap_test.cpp` | Unit-test location for heap ordering and removal. |
| `tests/unit/data_structures/sorting_test.cpp` | Unit-test location for sorting order and boundary cases. |
| `tests/unit/domain/book_test.cpp` | Unit-test location for book data and validation. |
| `tests/unit/domain/member_test.cpp` | Unit-test location for member data and validation. |
| `tests/unit/domain/loan_test.cpp` | Unit-test location for loan data and date/state rules. |
| `tests/unit/catalog/catalog_service_test.cpp` | Unit-test location for catalog CRUD and search. |
| `tests/unit/circulation/circulation_service_test.cpp` | Unit-test location for borrowing, returns, reservations, fines, and history. |
| `tests/unit/reports/report_service_test.cpp` | Unit-test location for inventory, popularity, and overdue reports. |
| `tests/unit/persistence/persistence_service_test.cpp` | Unit-test location for saving and restoring records. |
| `tests/integration/library_workflow_test.cpp` | Planned end-to-end test for a workflow across the library services. |
| `benchmarks/search_benchmark.cpp` | Planned comparison of linear search, the custom hash table, and the custom BST at multiple data sizes. |
| `docs/complexity_analysis.md` | Complexity analysis for the implemented structures and main operations. |
| `docs/test_cases.md` | Project test-case checklist, including validation and error scenarios. |

## DSA and code rules

- Implement required data structures and sorting algorithms yourselves. Do not use standard C++ containers or algorithms for core logic (`std::vector`, `std::map`, `std::sort`, and similar are not allowed).
- `std::string`, raw arrays/pointers, basic types, streams, and `<ctime>` are allowed. Agree as a team before adding external dependencies.
- Keep declarations in `.h` files and implementations in `.cpp` files. Use the `library_management` namespace, validate inputs, document operation complexity, and release owned memory.

Public repository: <https://github.com/bezmku/library-management-system>