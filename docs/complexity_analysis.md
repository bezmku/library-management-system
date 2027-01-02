# Complexity Analysis

This document analyzes the time and auxiliary space complexity of the implemented components in the **Library Management System**, based directly on the current `.cpp` implementations.

## Notation

| Symbol | Meaning |
| :--- | :--- |
| `n` | Number of elements stored in a data structure or array |
| `B` | Bucket count of a `HashTable` (`initialBucketCount > 0 ? initialBucketCount : 101`) |
| `c` | Initial capacity allocated for a `MinHeap` (`max(initialCapacity, 1)`) |
| `b` | Number of books in `BookRepository` |
| `m` | Number of members in `MemberRepository` |
| `l` | Number of loans in `LoanRepository` (active and returned) |
| `r` | Number of pending reservations in `CirculationService`'s shared `LinkedQueue` |
| `k` | Number of overdue loans returned/indexed by `ReportService::copyOverdueLoans` (`0 <= k <= l`) |
| `S` | Total byte length of serialized/parsed record text |

*String comparisons and copies are treated as `O(1)` unless stated otherwise (for unbounded string lengths of maximum size `L`, multiply key/field work by `L`).*

---

## 1. Custom Data Structures (`src/data_structures/`)

### `SinglyLinkedList`

Uses `head`, `tail`, and `listSize` pointers.

| Operation | Best / Average Time | Worst-Case Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- | :--- |
| `prepend(value)` | `O(1)` | `O(1)` | `O(1)` | Inserts at `head`; updates `tail` when empty. |
| `append(value)` | `O(1)` | `O(1)` | `O(1)` | Appends via `tail`. |
| `insertAt(index, value)` | `O(1)` (ends) / `O(n)` | `O(n)` | `O(1)` | Delegates to `prepend`/`append` at `0`/`size()`; traverses from `head` otherwise. |
| `removeAt(index)` | `O(1)` (front) / `O(n)` | `O(n)` | `O(1)` | Updates `tail` if last node removed. |
| `getAt(index, output)` | `O(1)` (front) / `O(n)` | `O(n)` | `O(1)` | Linear walk from `head`. |
| `contains(value)` | `O(1)` / `O(n)` | `O(n)` | `O(1)` | Linear scan. |
| `size()`, `isEmpty()` | `O(1)` | `O(1)` | `O(1)` | Reads cached count / `head`. |
| `print(output)` | `O(n)` | `O(n)` | `O(1)` | Streams each node in order. |
| `clear()`, destructor | `O(n)` | `O(n)` | `O(1)` | Iteratively deletes every node. |

### `LinkedQueue`

FIFO queue with `frontNode`, `backNode`, and `queueSize`.

| Operation | Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- |
| `enqueue(value)` | `O(1)` | `O(1)` | Appends at `backNode`. |
| `dequeue(output)` | `O(1)` | `O(1)` | Removes from `frontNode`; resets `backNode` when emptied. |
| `peek(output)` | `O(1)` | `O(1)` | Copies front value without removal. |
| `size()`, `isEmpty()` | `O(1)` | `O(1)` | Reads cached count / `frontNode`. |
| `clear()`, destructor | `O(n)` | `O(1)` | Iteratively deletes every node. |

### `LinkedStack`

LIFO stack with `topNode` and `stackSize`.

| Operation | Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- |
| `push(value)` | `O(1)` | `O(1)` | Inserts new node at `topNode`. |
| `pop(output)` | `O(1)` | `O(1)` | Removes `topNode`. |
| `peek(output)` | `O(1)` | `O(1)` | Copies top value without removal. |
| `size()`, `isEmpty()` | `O(1)` | `O(1)` | Reads cached count / `topNode`. |
| `clear()`, destructor | `O(n)` | `O(1)` | Iteratively deletes every node. |

### `HashTable`

Separate-chaining hash table using the `djb2` hash (`5381`, `hash = ((hash << 5) + hash) + byte`) over a **fixed** bucket array (`bucketCount` does not rehash automatically).

| Operation | Expected Time | Worst-Case Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- | :--- |
| `HashTable(initialBucketCount)` | `O(B)` | `O(B)` | `O(B)` | Allocates and zeroes `B` bucket pointers (default `101`). |
| `put(key, value)` | `O(1 + n/B)` | `O(n)` | `O(1)` | Rejects empty keys; updates in place or prepends a new chain entry. |
| `get(key, output)` | `O(1 + n/B)` | `O(n)` | `O(1)` | Walks only the hashed bucket chain. |
| `remove(key)` | `O(1 + n/B)` | `O(n)` | `O(1)` | Unlinks and frees the matching entry via pointer-to-pointer traversal. |
| `size()`, `isEmpty()` | `O(1)` | `O(1)` | `O(1)` | Reads cached `entryCount`. |
| `clear()`, destructor | `O(n + B)` | `O(n + B)` | `O(1)` | Deletes all entries and resets every bucket pointer. |

*Because there is no automatic rehashing, callers should size `initialBucketCount` proportionally to expected entries (e.g., `ReportService` uses `2n + 1` to keep load factor `<= 0.5`).*

### `BinarySearchTree`

Unbalanced BST ordered lexicographically by `(key, value)`. All traversals are iterative.

| Operation | Average Time | Worst-Case Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- | :--- |
| `insert(key, value)` | `O(log n)` | `O(n)` | `O(1)` | Rejects exact duplicate `(key, value)` pairs; skews on sorted input. |
| `remove(key, value)` | `O(log n)` | `O(n)` | `O(1)` | Two-child deletion swaps with leftmost node of right subtree. |
| `findFirst(key, value)` | `O(log n)` | `O(n)` | `O(1)` | Continues left on key match to find the smallest matching `value`. |
| `contains(key, value)` | `O(log n)` | `O(n)` | `O(1)` | Iterative search by `(key, value)`. |
| `copyInOrder(keys, values, capacity, written)` | `O(n)` | `O(n)` | `O(n)` | Allocates an explicit `const Node*[nodeCount]` stack for iterative in-order traversal. |
| `size()` | `O(1)` | `O(1)` | `O(1)` | Reads cached `nodeCount`. |
| `clear()`, destructor | `O(n)` | `O(n)` | `O(1)` | Flattens left children via right rotations before deleting (no recursion stack). |

### `MinHeap`

Array-backed binary min-heap of `DueDateEntry { dueAt, loanId }`, ordered by `dueAt` ascending with `loanId` ascending as a tie-breaker. Doubles capacity on overflow.

| Operation | Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- |
| `MinHeap(initialCapacity)` | `O(c)` | `O(c)` | Allocates raw array of size `max(initialCapacity, 1)` (default `16`). |
| `push(entry)` | `O(log n)` amortized / `O(n)` on growth | `O(1)` / `O(n)` on growth | Doubles array when full (guarded against `INT_MAX` overflow), then sifts up. |
| `peek(output)` | `O(1)` | `O(1)` | Returns root element `entries[0]`. |
| `pop(output)` | `O(log n)` | `O(1)` | Moves last element to root and sifts down. |
| `size()`, `isEmpty()` | `O(1)` | `O(1)` | Reads cached `heapSize`. |
| `clear()` | `O(1)` | `O(1)` | Resets `heapSize = 0` while retaining allocated capacity. |

### `mergeSort` (`sorting.h` / `sorting.cpp`)

Top-down recursive stable merge sort over `std::string*`.

| Case | Time | Auxiliary Space | Stable | Notes |
| :--- | :--- | :--- | :--- | :--- |
| Best / Average / Worst | `O(n log n)` | `O(n)` buffer + `O(log n)` stack | Yes (`<=`) | Single scratch buffer allocated once before recursion. |

---

## 2. Domain Models (`src/domain/`)

All operations on `Book`, `Member`, and `Loan` (constructors, getters, setters, `isAvailable`, `setCopyCounts`, `checkoutCopy`, `returnCopy`, `markReturned`, `isOverdue`) run in **`O(1)` time** and **`O(1)` auxiliary space** (excluding `std::string` copy length).

---

## 3. Repositories (`src/repositories/`)

All three in-memory repositories store records in dynamically doubling raw arrays (`InMemoryBookRepository` and `InMemoryMemberRepository` start at capacity `8`; `InMemoryLoanRepository` starts at capacity `16`).

| Repository | `add` | `update` | `removeById` | `findById` / `findByIsbn` | `copyAll` / `copyByMemberId` | `size` | `clear` |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| `InMemoryBookRepository` | `O(b)` | `O(b)` | `O(b)` | `O(b)` | `O(b)` | `O(1)` | `O(1)` (retains capacity) |
| `InMemoryMemberRepository` | `O(m)` | `O(m)` | `O(m)` | `O(m)` | `O(m)` | `O(1)` | `O(1)` (retains capacity) |
| `InMemoryLoanRepository` | `O(l)` | `O(l)` | N/A | `O(l)` | `O(l)` | `O(1)` | `O(l)` (`delete[]` frees array) |

*Implementation note:* Although array doubling in `add` is amortized `O(1)`, all three repositories perform a linear duplicate check (`indexOf` / loop for ID and, for books, ISBN), so total `add` time is **`O(n)`**. (In particular, `InMemoryLoanRepository::add` in `src/repositories/loan_repository.cpp` has a comment labeling it "O(1) amortised", which applies only to the array growth step, not the preceding `indexOf` duplicate scan.) Replacing the linear scans with `HashTable` indexes would drop ID/ISBN lookups to expected `O(1)`.

---

## 4. Services (`src/services/`)

### `CatalogService` (`src/services/catalog_service.cpp`)

| Operation | Time (with in-memory repos) | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- |
| `addBook`, `editBook` | `O(b)` | `O(1)` | Validates fields then delegates to `BookRepository`. |
| `removeBook` | `O(b)` | `O(1)` | Finds book, blocks removal if copies are checked out, removes by shifting. |
| `findBookById`, `findBookByIsbn` | `O(b)` | `O(1)` | Linear scan through `BookRepository`. |
| `findBooksByTitle` / `Author` / `Category` | `O(b)` | `O(b)` | Snapshots all books via `copyAll` and scans exact, case-sensitive matches. |
| `addMember`, `editMember`, `removeMember`, `findMemberById` | `O(m)` | `O(1)` | Validates fields then delegates to `MemberRepository`. |

### `CirculationService` (`src/services/circulation_service.cpp`)

Pending reservations across all books are stored in one shared `LinkedQueue` as `"bookId|memberId"` entries; read-only and targeted operations rotate the full queue to preserve FIFO order.

| Operation | Time (with in-memory repos) | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- |
| `borrowBook` | `O(b + m + l)` | `O(1)` | Verifies member, book, loan ID uniqueness; rolls back book copy count on loan-add failure. |
| `returnBook` | `O(b + l)` | `O(1)` | Finds loan, checks state/date, restores copy; rolls back book count on loan-update failure. |
| `reserveBook` | `O(b + m + r)` | `O(1)` | Validates book & member existence, rotates queue to reject duplicates, enqueues at back. |
| `cancelReservation` | `O(r)` | `O(1)` | Rotates queue once, omitting first matching entry. |
| `serveNextReservation` | `O(b + r)` | `O(1)` | Confirms book availability, rotates queue to remove earliest entry for `bookId`. |
| `copyReservations` | `O(r)` | `O(1)` | Rotates queue once, copying matching member IDs into caller buffer. |
| `copyMemberHistory` | `O(l)` | `O(1)` | Delegates to `LoanRepository::copyByMemberId`. |
| `copyOverdueLoans` | `O(l)` | `O(l)` | Snapshots all loans via `copyAll`, retains overdue entries in repository order. |
| `calculateFine` | `O(l)` | `O(1)` | Looks up loan, computes whole overdue days (`overdueSeconds / 86400`). |

### `ReportService` (`src/services/report_service.cpp`)

| Operation | Expected Time | Worst-Case Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- | :--- |
| `getInventory` | `O(b)` | `O(b)` | `O(b)` | Single snapshot via `copyAll`; validates `0 <= available <= total` and `INT_MAX` overflow before writing `output`. |
| `copyMostPopularBooks` | `O(b + l + b log b)` | `O(b * l + b log b)` | `O(b + l)` | Indexes book IDs in `HashTable(2b + 1)` to count active + returned loans in expected `O(1)` per loan, then runs a custom stable merge sort on `(checkoutCount desc, title asc)`. Worst case occurs only if all `b` book IDs collide into one bucket. |
| `copyOverdueLoans` | `O(l + k log k)` | `O(l + k^2)` | `O(l + k)` | Two-pass filter to count `k` overdue loans, indexes loan IDs in `HashTable(2k + 1)`, inserts `DueDateEntry` into `MinHeap(k)`, and pops earliest `dueAt` (then `loanId` asc). Worst case occurs only if all `k` overdue loan IDs collide into one bucket. |

*Comparison with `CirculationService::copyOverdueLoans`:* `CirculationService` returns overdue loans in repository order in `O(l)` time, whereas `ReportService` uses `MinHeap` + `HashTable` to rank the most overdue loans first in expected `O(l + k log k)` time.

### `PersistenceService` (`src/services/persistence_service.cpp`)

Uses a line-oriented, backslash-escaped text format (`LMS_DATA_V1`) with `|` as delimiter (`\\`, `\|`, `\n`, `\r`, `\0` escaped).

| Operation | Time | Auxiliary Space | Notes |
| :--- | :--- | :--- | :--- |
| `save(filePath, books, members, loans)` | `O(b + m + l + S)` | `O(b + m + l)` | Snapshots and validates all records before opening/truncating `filePath`, then writes escaped lines sequentially. |
| `load(filePath, books, members, loans)` | `O(S + b + m + l)` + repo `add()` cost (`O(b^2 + m^2 + l^2)` with linear in-memory repos) | `O(b + m + l)` | Checks destination repos are empty, parses and validates the entire file into doubling raw arrays (`initial capacity = 16`), then inserts all records. Clears all three repos if any `add()` fails (all-or-nothing rollback). |

---

## 5. Search Benchmark (`benchmarks/search_benchmark.cpp`)

The benchmark compares linear array search, `HashTable(count)` (djb2 separate chaining, load factor `1.0`), and unbalanced `BinarySearchTree` (inserted in permuted order `(index * 7919) % count`) over `20,000` successful lookups of the middle key `keys[count / 2]`.

Measured locally with `g++ (Rev7, Built by MSYS2 project) 16.2.0` (`-std=c++11 -O2` on Windows):

| Entries | Linear (ms) | Hash Table (ms) | BST (ms) |
| ---: | ---: | ---: | ---: |
| 1,000 | 39.293 | 0.512 | 3.087 |
| 5,000 | 173.641 | 0.315 | 2.891 |
| 10,000 | 394.909 | 0.618 | 4.541 |

### Observations

- **Linear search** scales linearly (`O(n)`): `10x` entries (`1,000 -> 10,000`) increases runtime by `~10.05x` (`39.293 ms -> 394.909 ms`).
- **Hash table** stays near constant (`O(1)` expected): `0.315-0.618 ms` across all three sizes (`~639x` faster than linear search at `10,000` entries). Because `HashTable` does not rehash automatically, setting `bucketCount = count` keeps chain length small.
- **BST** grows very slowly (`O(log n)` average under permuted insertion): `3.087 ms -> 4.541 ms` (`~87x` faster than linear search at `10,000` entries), though sorted insertion order would degrade it to `O(n)`.

*Note: Exact timings vary with CPU, OS scheduler, compiler optimization level, and memory cache behavior.*

---

## 6. Key Optimization Opportunities

1. **Repository indexing:** Backing `InMemoryBookRepository`, `InMemoryMemberRepository`, and `InMemoryLoanRepository` with `HashTable` indexes for ID/ISBN would reduce `add`, `update`, `findById`, and `findByIsbn` from `O(n)` to expected `O(1)`, and reduce `PersistenceService::load` insertion cost from `O(b^2 + m^2 + l^2)` to expected `O(b + m + l)`.
2. **Automatic rehashing in `HashTable`:** Resizing buckets when load factor exceeds a threshold (e.g., `0.75`) keeps expected `O(1)` lookup even when initial entry count is unknown.
3. **Self-balancing tree:** Upgrading `BinarySearchTree` to AVL or Red-Black would guarantee `O(log n)` worst-case time on sorted keys.
4. **Per-book reservation queues:** Partitioning `CirculationService`'s reservations by `bookId` (e.g., mapping `bookId` to a queue) avoids rotating unrelated books' entries.
