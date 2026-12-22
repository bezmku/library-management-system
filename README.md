# Library Management System

A C++ Data Structures and Algorithms (DSA) course project for managing a library's books, members, loans, returns, reservations, overdue fines, and reports. The application is being designed in separate layers: a reusable core, a console interface, and a future GUI that can use the same core without tying business logic to a particular screen or operating system.

## Project status

This repository is a team-ready project scaffold, not a finished application. The custom singly linked list and linked queue and their demo programs are implemented. Public headers now define the planned contracts for the remaining data structures, domain models, repositories, services, application facade, and UI boundaries; their source implementations and tests are still to be completed by the team. At present, the runnable programs are the two data-structure demos.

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

The assignments below name one owner for each area and its tests, to reduce conflicts and let everyone work against the public interfaces or local test doubles instead of waiting for another person's implementation. The scope is balanced across independent DSA, catalog, circulation, reports/persistence, and application work. Public header signatures and the shared contracts below are the starting agreement; coordinate any interface change before merging.

| Member | Owns | Main deliverable |
| --- | --- | --- |
| **1 — Absariw Mesafint** (`UGR/0742/17`) | `src/data_structures/`, `tests/unit/data_structures/`; `examples/`; `benchmarks/search_benchmark.cpp`; data-structure headers only if an agreed contract needs correction | Implement, test, and demonstrate the custom list, queue, stack, hash table, BST, min-heap, and sorting algorithm. Build the linear-search vs. hash-table vs. BST benchmark. This work has no dependency on library-domain classes. |
| **2 — Beza Mitiku** (`UGR/5114/17`) | `src/domain/book.cpp`, `src/domain/member.cpp`; `src/repositories/book_repository.cpp`, `src/repositories/member_repository.cpp`; `src/services/catalog_service.cpp`; book/member/catalog unit tests | Implement the book/member models, repository contracts, catalog CRUD, and ID/ISBN/title/author/category search against the published headers. Use local fake indexes or repository doubles if Person 1's implementations are not ready. |
| **3 — Dagmawi Zelealem** (`UGR/0077/17`) | `src/domain/loan.cpp`; `src/repositories/loan_repository.cpp`; `src/services/circulation_service.cpp`; loan and circulation unit tests | Implement borrowing, returns, due dates, overdue/fine calculations, per-book reservations, and member history against the published interfaces. Use fake book/member repositories in tests so catalog implementation timing does not block this work. |
| **4 — Fikiretsion Tasew** (`UGR/8585/17`) | `src/services/report_service.cpp`, `src/services/persistence_service.cpp`; report and persistence unit tests; `docs/complexity_analysis.md`, `docs/test_cases.md` | Implement inventory/popularity/overdue reports and file save/load against the domain/repository contracts. Work with fixture records or fake repositories and do not depend on the UI. |
| **5 — Gebremariam Godad** (`UGR/2596/17`) | `src/library.cpp`; UI headers/sources; `src/app/main.cpp`; `tests/integration/library_workflow_test.cpp`; `CMakeLists.txt` | Implement the facade, console menu and input validation, then integrate the completed modules and run workflow tests. Keep the GUI adapter framework-neutral until the GUI phase is agreed. Coordinate integration rather than reimplementing another member's module. |

### How to work independently

- The public `.h` signatures in this scaffold are the agreed starting contracts. A module owner implements its `.cpp` and tests without changing another module's internals; propose shared signature changes before editing them.
- Use fake repositories, fixture records, or small local test doubles when another module is unfinished; replace them with the real implementation during integration.
- Keep dependencies one-way: data structures do not know about library records; domain records do not know about repositories; services use records and repository APIs; the console and future GUI call the `Library` facade/services.
- Do not expose internal node pointers or ownership across modules. Avoid standard-library containers/algorithms for core DSA logic; use the team's own structures and the raw-array/output-parameter conventions declared in the headers. Array APIs receive a capacity and report the number of records written.
- Mutating repository, catalog, and circulation operations return `OperationStatus` so services and the UI can distinguish invalid input, duplicates, unavailable books, already-returned loans, and other outcomes. Query methods use `bool` for found/success and caller-owned output arrays for multiple results.
- Member 5 coordinates final integration and `CMakeLists.txt`; each feature owner supplies their sources and tests rather than directly editing another member's implementation.

## File-by-file guide

Public headers declare types, method signatures, and cross-module rules. Except for the linked list and queue, matching implementation files are still placeholders for their assigned owners; tests, benchmark, and design documents are also planned work rather than completed functionality.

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
| `common/operation_status.h` | Shared outcome codes used by catalog, circulation, and application operations. |
| `data_structures/linked_stack.h` | API for the custom string stack, including `push`, `pop`, and `peek`. |
| `data_structures/hash_table.h` | API for a string-key/value separate-chaining hash table. |
| `data_structures/binary_search_tree.h` | API for an ordered key/value BST with in-order array output. |
| `data_structures/min_heap.h` | Due-date/loan-ID heap entry and min-heap API. |
| `data_structures/sorting.h` | Declaration for the project's stable string merge sort. |
| `domain/book.h` | Book fields and operations for copy counts and availability. |
| `domain/member.h` | Member ID, name, and contact model. |
| `domain/loan.h` | Loan IDs, timestamps, return state, and overdue query. |
| `repositories/book_repository.h` | Abstract book storage, lookup, and caller-owned array-copy contract. |
| `repositories/member_repository.h` | Abstract member storage and lookup contract. |
| `repositories/loan_repository.h` | Abstract loan storage, member-history, and array-copy contract. |
| `services/catalog_service.h` | Book/member CRUD and exact title/author/category search API. |
| `services/circulation_service.h` | Borrow, return, reservations, history, overdue, and fine API. |
| `services/report_service.h` | Inventory, popularity, and overdue report data/API. |
| `services/persistence_service.h` | File save/load API using repository interfaces. |
| `library.h` | Application facade shared by console and future GUI clients. |
| `ui/console_menu.h` | Console menu API with injectable input/output streams. |
| `ui/gui_adapter.h` | Framework-neutral bridge to the shared `Library` facade. |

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