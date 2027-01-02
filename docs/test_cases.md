# Project Test Cases Checklist

This checklist documents unit, validation, error-handling, and planned integration test cases across the **Library Management System**, mapped to the team's test executables and latest verification status.

## Status Summary

Verified locally on Windows with `g++ (Rev7, Built by MSYS2 project) 16.2.0` (`-std=c++11`), `cmake 4.5.1` / `ctest 4.5.1`, and `ninja 1.13.2`. Direct `g++` checks compiled all 20 `library_management_core` source files and passed all 14/14 unit test suites (with `-Wall -Wextra -Wpedantic -Werror` on Member 4's tests). CMake/CTest built all 47 targets (including `report_service.cpp` and `persistence_service.cpp` in `liblibrary_management_core.a`), passed all 10/10 registered CTest targets (`0.90 s`), and ran `run_demo.ps1`.

| Suite | Test File | Registered in `CMakeLists.txt` | Direct `g++` Status |
| :--- | :--- | :--- | :--- |
| Data Structures (7 suites) | `tests/unit/data_structures/*_test.cpp` | Yes | Passed (7/7) |
| Book Domain | `tests/unit/domain/book_test.cpp` | Yes | Passed |
| Member Domain | `tests/unit/domain/member_test.cpp` | Yes | Passed |
| Loan Domain | `tests/unit/domain/loan_test.cpp` | No (pending Member 5) | Passed |
| Catalog Service | `tests/unit/catalog/catalog_service_test.cpp` | Yes | Passed |
| Circulation Service | `tests/unit/circulation/circulation_service_test.cpp` | No (pending Member 5) | Passed |
| Report Service | `tests/unit/reports/report_service_test.cpp` | No (pending Member 5) | Passed |
| Persistence Service | `tests/unit/persistence/persistence_service_test.cpp` | No (pending Member 5) | Passed |
| End-to-End Workflow | `tests/integration/library_workflow_test.cpp` | No (empty stub) | Pending Member 5 |

---

## 1. Custom Data Structures (Member 1)

| ID | Component | Scenario / Validation | Expected Result | Test File | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| DS-01 | `SinglyLinkedList` | `prepend`, `append`, `insertAt`, `removeAt`, `getAt`, `contains`, `clear` + invalid indices | Preserves order, tracks `size`/`isEmpty`, rejects negative or out-of-range indices, releases all nodes on clear | `singly_linked_list_test.cpp` | Pass |
| DS-02 | `LinkedQueue` | FIFO `enqueue`, `dequeue`, `peek`, empty dequeue/peek, `clear` | Removes in arrival order; returns `false` when empty; resets size and tail cleanly | `linked_queue_test.cpp` | Pass |
| DS-03 | `LinkedStack` | LIFO `push`, `pop`, `peek`, empty pop/peek, `clear` | Removes in reverse push order; returns `false` when empty | `linked_stack_test.cpp` | Pass |
| DS-04 | `HashTable` | Insert, update existing key, collisions, lookup, removal, empty key rejection, `clear` | Expected `O(1)` lookup; empty key returns `false`; `size` matches active entries | `hash_table_test.cpp` | Pass |
| DS-05 | `BinarySearchTree` | Ordered insert, duplicate `(key, value)` rejection, `findFirst`, `contains`, 0/1/2-child `remove`, `copyInOrder` (including undersized/null buffer), `clear` | Lexicographic ordering by `(key, value)`; `copyInOrder` fails on null/small output | `binary_search_tree_test.cpp` | Pass |
| DS-06 | `MinHeap` | `push` beyond initial capacity, `peek`, `pop` ordered by `dueAt` then `loanId`, empty pop/peek, `clear` | Earliest due date popped first with deterministic `loanId` tie-breaker | `min_heap_test.cpp` | Pass |
| DS-07 | `mergeSort` | Unsorted, sorted, reverse, duplicate, single-element, empty, and null array with positive count | Sorted lexicographically ascending; returns `false` for `nullptr` when `count > 0` | `sorting_test.cpp` | Pass |

---

## 2. Domain Models (Members 2 & 3)

| ID | Model | Scenario / Validation | Expected Result | Test File | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| DOM-01 | `Book` | Default construction and populated accessors | Empty defaults, `0` copies, unavailable; populated fields preserved | `book_test.cpp` | Pass |
| DOM-02 | `Book` | `checkoutCopy`, `returnCopy`, `setCopyCounts` boundaries | Rejects checkout at `0`, return at `total`, negative counts, or `available > total` without mutation | `book_test.cpp` | Pass |
| DOM-03 | `Member` | Default construction, populated accessors, `setName`, `setContact` | Editing updates name/contact while preserving `id` | `member_test.cpp` | Pass |
| DOM-04 | `Loan` | Default and populated construction | Starts active (`returned == false`, `returnedAt == 0`) | `loan_test.cpp` | Pass |
| DOM-05 | `Loan` | `markReturned` once, duplicate return, before `borrowedAt`, equal to `borrowedAt` | Accepts `when >= borrowedAt` exactly once; rejects earlier or duplicate return | `loan_test.cpp` | Pass |
| DOM-06 | `Loan` | `isOverdue(asOf)` before, at, and after `dueAt`, and after late return | True only when `!returned && asOf > dueAt` | `loan_test.cpp` | Pass |

---

## 3. Catalog Service (Member 2)

| ID | Scenario / Validation | Expected Result | Status |
| :--- | :--- | :--- | :--- |
| CAT-01 | Add empty book; add valid book; duplicate ID; duplicate ISBN | `invalidInput`, `success`, `alreadyExists`, `alreadyExists` | Pass |
| CAT-02 | Multiple books sharing title/author/category | Allowed as long as ID and ISBN are unique | Pass |
| CAT-03 | `findBookById`, `findBookByIsbn` (existing and missing) | Returns `true` with record or `false` | Pass |
| CAT-04 | `findBooksByTitle` / `Author` / `Category` exact & case-sensitive matching | Returns all exact matches; lowercase mismatch returns `0` matches | Pass |
| CAT-05 | Search capacity edge cases (`0` on empty, undersized, `nullptr` with `> 0`, negative) | `true` for `0` on empty; `false` with accurate `resultCount` otherwise | Pass |
| CAT-06 | Edit book updates ISBN and title | Old ISBN/title no longer match; new values searchable | Pass |
| CAT-07 | Remove book (empty ID, missing, checked-out copy, fully available) | `invalidInput`, `notFound`, `unavailable`, `success` | Pass |
| CAT-08 | Member CRUD (empty, add, duplicate ID, edit, edit missing, remove empty/missing/existing) | Appropriate `OperationStatus` and updated lookup results | Pass |

---

## 4. Circulation Service (Member 3)

| ID | Scenario / Validation | Expected Result | Status |
| :--- | :--- | :--- | :--- |
| CIR-01 | Valid borrow | Checks out 1 copy, stores active loan, returns `success` | Pass |
| CIR-02 | Borrow validation (empty IDs, `dueAt <= borrowedAt`, missing book/member, no copies, duplicate loan ID) | `invalidInput` / `notFound` / `unavailable` / `alreadyExists`; copy counts untouched | Pass |
| CIR-03 | Valid return; empty/missing/already-returned loan; `returnedAt < borrowedAt` | Restores copy once; rejects invalid/duplicate returns without mutation | Pass |
| CIR-04 | Reservations FIFO per book; serve blocked while unavailable; duplicate rejected; unknown book/member rejected | Strict per-book FIFO order; duplicate returns `alreadyExists` | Pass |
| CIR-05 | Cancel reservation preserves order; `copyReservations` reports undersized capacity | Other queued entries keep arrival order; returns `false` when truncated | Pass |
| CIR-06 | `copyMemberHistory` isolates member and keeps returned loans | Only target member's active + returned loans returned | Pass |
| CIR-07 | `copyOverdueLoans` filters unreturned loans strictly past `dueAt` | Excludes returned-late and not-yet-due loans | Pass |
| CIR-08 | `calculateFine` whole overdue days, zero before/at due, stops at return date, unknown loan / negative rate | Truncates partial days (`2d 23h -> 2d`); returns `false` and `fine = 0.0` on invalid input | Pass |

---

## 5. Report Service (Member 4 — `tests/unit/reports/report_service_test.cpp`)

| ID | Scenario / Validation | Expected Result | Status |
| :--- | :--- | :--- | :--- |
| RPT-01 | Default `InventoryReport` and `PopularBookReport` constructors | All numeric counts initialized to `0`; default `Book` empty | Pass |
| RPT-02 | Empty repositories (`getInventory`, `copyMostPopularBooks`, `copyOverdueLoans`) | `getInventory` writes all zeros; both `copy*` methods return `true` with `copied = 0` even for `(nullptr, 0)` | Pass |
| RPT-03 | `getInventory` aggregates mixed catalog (partial checkout, all out, zero-copy title) | Correct `bookTitles`, `totalCopies`, `availableCopies`, and `checkedOutCopies` | Pass |
| RPT-04 | `getInventory` error handling (`copyAll` failure, `available > total`, `INT_MAX` overflow) | Returns `false` and leaves caller's `output` unchanged | Pass |
| RPT-05 | `copyMostPopularBooks` counts active + returned loans and includes zero-checkout books | Exact counts; zero-checkout titles appear last | Pass |
| RPT-06 | `copyMostPopularBooks` ordering and stability | `checkoutCount` descending, then `title` ascending; exact ties preserve repository order | Pass |
| RPT-07 | `copyMostPopularBooks` ignores loans whose `bookId` is missing from catalog | Orphaned loan history does not crash or fabricate catalog entries | Pass |
| RPT-08 | `copyMostPopularBooks` capacity & error cases (`< 0`, `nullptr` with `> 0`, `0` on non-empty, undersized, `copyAll` failure) | Returns `false`; undersized buffer receives top `capacity` ranked entries and `copied = capacity` | Pass |
| RPT-09 | `copyOverdueLoans` boundary filtering | Excludes loans due before/at `asOf` and returned loans (even returned late) | Pass |
| RPT-10 | `copyOverdueLoans` ordering (`MinHeap`) | Ordered by earliest `dueAt` first, then `loanId` ascending on ties | Pass |
| RPT-11 | `copyOverdueLoans` capacity, `copyAll` failure, empty/duplicate overdue loan IDs | Returns `false`; undersized buffer receives most overdue `capacity` entries; empty-overdue allows `(nullptr, 0)` | Pass |

---

## 6. Persistence Service (Member 4 — `tests/unit/persistence/persistence_service_test.cpp`)

| ID | Scenario / Validation | Expected Result | Status |
| :--- | :--- | :--- | :--- |
| PER-01 | Empty repositories save/load round-trip | Writes `LMS_DATA_V1` header; reloads cleanly with zero records | Pass |
| PER-02 | Full round-trip of books, members, active loans, and returned loans | Every field and return state (`returned`, `returnedAt`) preserved | Pass |
| PER-03 | Special characters and path spaces (`|`, `\`, `\n`, `\r`, `\r\n`, `\0`, quotes, commas, UTF-8 Amharic text, empty optional fields, spaces in file path) | Lossless round-trip without delimiter injection or truncation | Pass |
| PER-04 | Historical loan referencing a removed book/member | Saves and reloads cleanly | Pass |
| PER-05 | CRLF line endings, interleaved `LOAN`/`MEMBER`/`BOOK` order, missing trailing newline | Loads all records cleanly | Pass |
| PER-06 | Save errors (empty path, missing directory, corrupted `available > total`, `dueAt <= borrowedAt`, `copyAll` failure) | Returns `false`; existing valid file on disk is not overwritten | Pass |
| PER-07 | Malformed files (empty, wrong header, unknown tag, wrong field count, dangling `\`, unknown escape `\x`, mid-line `\r`, bad/negative/overflow integers, invalid `returnedFlag`, inconsistent loan timestamps) | Returns `false`; destination repositories stay empty | Pass |
| PER-08 | Empty path, missing file, non-empty destination repositories | Returns `false`; existing repository data preserved untouched | Pass |
| PER-09 | Atomic rollback on mid-file corruption, duplicate ID/ISBN, and injected repository `add()` `storageError` | Returns `false`; all three repositories rolled back to empty (`size() == 0`) | Pass |
| PER-10 | Dynamic array growth (`50` books, `50` members, `50` loans — exceeds initial capacity `16` multiple times) | All 150 records round-trip accurately | Pass |

---

## 7. Integration, Facade & Console UI (Member 5 — Planned)

These cases remain pending until Member 5 wires `Library::save`/`Library::load`, completes `ConsoleMenu` handlers (currently options 3–14 except Search print placeholders), and populates `tests/integration/library_workflow_test.cpp` and `CMakeLists.txt`.

| ID | Scenario / Validation | Expected Result | Status |
| :--- | :--- | :--- | :--- |
| INT-01 | Full lifecycle through `Library` facade (add books/members, borrow, reserve, return, serve reservation, calculate fine, reports) | Consistent copy counts, history, inventory, popularity, and overdue results | Pending |
| INT-02 | Save via `Library::save`, recreate fresh `Library`, load via `Library::load` | Catalog, members, active/returned loans, and reports match pre-save state | Pending (`Library::save`/`load` currently return `false`) |
| INT-03 | `Library::copyOverdueLoans` delegation check | Confirm whether facade should call `reports.copyOverdueLoans` (due-date ordered) or `circulation.copyOverdueLoans` (repo order) | Pending team confirmation |
| INT-04 | Register `loan_test`, `circulation_service_test`, `report_service_test`, and `persistence_service_test` in `CMakeLists.txt` | `ctest` executes all 14 unit tests plus integration workflow test | Pending |
| UI-01 | `ConsoleMenu` integer validation (non-numeric, trailing text, out-of-range, overflow, EOF) | Prompts retry cleanly without infinite loop or crash; exits on EOF | Pending |
| UI-02 | `ConsoleMenu` handlers for Edit/Remove Book, Member CRUD, Borrow/Return/Reserve/Cancel, View Inventory, Save/Load | Calls `Library` facade and prints readable `OperationStatus` / report output | Pending |
