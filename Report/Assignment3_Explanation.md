# Assignment 3 — Beginner-Friendly Learning & Viva Guide

**Student:** Fahad Hussain (`F24-0638`, Section C)  
**System:** Library Book Request System (`RR = 38`, `T = 3`, `U = 8`, `N = 11`)  
**Source File:** `Source_Code/Assignment3.cpp`

---

## 1. Personalized Parameters at a Glance

- `RR = 38`, `T = 3`, `U = 8`
- Assigned system (`U = 8`): **Library Book Request System**
- `N = 8 + (38 mod 5) = 8 + 3 = 11` records
- Priority formula: `Priority(k) = ((k × 10 + 3) mod 3) + 1`
  - `3801` (P2), `3802` (P3), `3803` (P1), `3804` (P2), `3805` (P3), `3806` (P1), `3807` (P2), `3808` (P3), `3809` (P1), `3810` (P2), `3811` (P3)
- VIP Record: `3899` (Priority `1`)
- Existing Search ID: `3806` | Missing Search ID: `3800`

---

## 2. Data Structures & Algorithms Explained

### A. Queue (Using a Singly Linked List)
- **Definition:** A linear data structure that follows **FIFO (First In, First Out)** — the first book request added is the first one served.
- **How it works:** We keep two pointers: `frontNode` (for removing) and `rearNode` (for adding). `enqueue()` creates a new node and attaches it after `rearNode`. `dequeue()` removes `frontNode` and moves `frontNode` to the next node.
- **Why it is used:** Fair service — students who request books first are served first.
- **In my code:** Class `LinkedQueue` in `Assignment3.cpp` with `enqueue()`, `dequeue()`, `front()`, `isEmpty()`, `size()`, `display()`, and a destructor to free memory.
- **Simple example:** Enqueue `3801`, `3802`, `3803`. First `dequeue()` removes `3801`; front becomes `3802`, rear stays `3803`.
- **Time Complexity:** `enqueue()` = **O(1)**, `dequeue()` = **O(1)**, `front()` = **O(1)**, `display()` = **O(n)**.

### B. Priority Queue (Using a Sorted Singly Linked List)
- **Definition:** A queue where every item has a priority number, and higher-priority items (smaller number: `1` before `2` before `3`) are served first.
- **How it works:** On every `insert()`, we walk from `head` until we find the right sorted position. Crucially, our loop condition is `curr->next->data.priority <= r.priority`. Using `<=` means a new record with the **same** priority is placed **after** all earlier records of that same priority — this is **stable insertion** (FIFO tie-breaking).
- **Why it is used:** Urgent book requests (e.g., exam revision or lab quiz prep) should be processed before normal 14-day requests.
- **In my code:** Class `SortedPriorityQueue` with `insert()`, `serve()`, `isEmpty()`, `size()`, and `display()`.
- **Serving Order for my 11 records:**
  - Priority 1: `3803, 3806, 3809`
  - Priority 2: `3801, 3804, 3807, 3810`
  - Priority 3: `3802, 3805, 3808, 3811`
- **Time Complexity:** `insert()` = **O(n)** (linear scan), `serve()` = **O(1)** (always remove `head`). (Compare with a **binary heap**, where insertion is **O(log n)**.)

### C. Deque (Double-Ended Queue Using a Doubly Linked List)
- **Definition:** A generalized queue that allows insertion and deletion at **both** the front and the rear.
- **How it works:** Each node has **two** pointers: `prev` and `next`. That lets `deleteRear()` jump directly to `rearNode->prev` in **O(1)** time without walking from the front.
- **Why it is used:** Normal requests enter at the rear, while VIP request `3899` enters immediately at the front, and canceled/most-recent requests can be removed from the rear.
- **In my code:** Class `LinkedDeque` with `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `isEmpty()`, `size()`, and `display()`.
- **Time Complexity:** All four end operations = **O(1)**; `display()` = **O(n)**.

### D. Linear Search
- **Definition:** Checks every element of an array one by one from index `0` until the target is found or the array ends.
- **Why it is used:** Works on unsorted arrays and is simple to write for small datasets.
- **In my code:** `linearSearch(arr, size, targetId, foundIndex)` returns total comparisons.
  - `3806`: **FOUND at index 5** in **6 comparisons**.
  - `3800`: **NOT FOUND** in **11 comparisons**.
- **Time Complexity:** Best **O(1)**, Average/Worst **O(n)**.

### E. Manual Bubble Sort & Binary Search
- **Definition:** **Bubble Sort** repeatedly compares adjacent elements and swaps them if they are out of order. **Binary Search** repeatedly cuts a **sorted** array in half by comparing `targetId` with `arr[mid]`.
- **Why it is used:** Binary Search requires sorted data but finds targets dramatically faster on large datasets.
- **In my code:** `bubbleSortById()` sorts a working copy ascending by `id` (with early-exit optimization if already sorted), then `binarySearch()` prints `low`, `mid`, `high`, and `arr[mid].id` at each step.
  - `3806`: **FOUND at index 5** in **1 comparison** (`low=0, mid=5, high=10`).
  - `3800`: **NOT FOUND** in **3 comparisons** (`mid=5 -> 3806`, `mid=2 -> 3803`, `mid=0 -> 3801`).
- **Time Complexity:** Bubble Sort = **O(n²)** worst / **O(n)** best (already sorted with early exit). Binary Search = **O(log n)** worst / **O(1)** best.

---

## 3. Hand-Drawn Diagram Instructions (Part 5A)

On a **separate blank page** of your printed report, draw with a **pen** the state of your **Priority Queue after inserting the first four records**:
- Record 1: `3801`, Priority `2`
- Record 2: `3802`, Priority `3`
- Record 3: `3803`, Priority `1`
- Record 4: `3804`, Priority `2`

**Exact order your hand-drawn diagram must show:**
```text
HEAD ──► [ 3803 | P:1 | • ] ──► [ 3801 | P:2 | • ] ──► [ 3804 | P:2 | • ] ──► [ 3802 | P:3 | NULL ]
```
Notice why `3801` appears **before** `3804`: both have Priority `2`, and `3801` arrived earlier! Clearly label `HEAD`, each node's **Record ID**, **Priority**, **next arrow**, and `NULL` at the end.

---

## 4. 16 Viva Questions & Simple Answers (Assignment 3)

1. **What is the FIFO principle?**  
   First In, First Out: the element inserted first is removed first, like students standing in a library counter line.
2. **Why did you use `frontNode` and `rearNode` in your linked queue?**  
   Keeping both pointers lets us insert at the rear and delete from the front in **O(1)** time without traversing the whole list.
3. **What happens when you dequeue the last element in a linked queue?**  
   `frontNode` becomes `nullptr`, so we must also set `rearNode = nullptr`; otherwise `rearNode` becomes a dangling pointer.
4. **How does your program handle dequeue on an empty queue?**  
   It checks `isEmpty()` first, prints a `[Queue Underflow]` message, and returns `false` without dereferencing a null pointer.
5. **What is a Priority Queue?**  
   A data structure where each element has a priority level and the highest-priority element is served first regardless of arrival order.
6. **How do you preserve arrival order for equal-priority records?**  
   In `insert()`, we use `<=` (`curr->next->data.priority <= r.priority`), so a new node skips past existing nodes with equal priority and lands behind them.
7. **What is the difference between `O(n)` sorted linked list insertion and `O(log n)` binary heap insertion?**  
   A sorted linked list may scan all `n` nodes one by one; a binary heap only bubbles up along the height of a balanced tree, which is `log₂(n)` steps.
8. **What is a Deque and how is it different from a normal queue?**  
   A Deque (double-ended queue) supports insertion and deletion at **both** ends, whereas a normal queue only inserts at the rear and deletes from the front.
9. **Why is a doubly linked list better than a singly linked list for a Deque?**  
   Because `deleteRear()` needs access to the second-last node; with a `prev` pointer it takes **O(1)** instead of **O(n)**.
10. **What is a memory leak, and how did you prevent it?**  
    Allocating nodes with `new` and forgetting to `delete` them wastes RAM. Each class has a destructor (`~LinkedQueue`, `~SortedPriorityQueue`, `~LinkedDeque`) that deletes every remaining node.
11. **Why must an array be sorted before running Binary Search?**  
    Binary Search discards half of the array based on comparing with the middle element, which is only valid if values are in sorted order.
12. **Why did you write `mid = low + (high - low) / 2` instead of `(low + high) / 2`?**  
    Both give the same index for small arrays, but `low + (high - low) / 2` prevents integer overflow for very large indices.
13. **Compare your Linear Search and Binary Search comparison counts for `3800`.**  
    Linear Search checked all **11** records before concluding `3800` is missing, while Binary Search checked only **3** elements (`3806`, `3803`, `3801`).
14. **How did you generate your personalized priorities?**  
    Using the formula `((k * (U + 2) + T) mod 3) + 1` with `T = 3`, `U = 8`, directly inside `computePriority(k)` in C++.
15. **How does your program retrieve the live system date and time?**  
    Using `<ctime>`: `time(nullptr)` gets the current timestamp, `localtime()` converts it to local time, and `put_time()` formats it inside the banner.
16. **Did you use any prohibited STL containers?**  
    No. Only `<iostream>`, `<string>`, `<ctime>`, `<iomanip>`, and `<limits>` are included; all linked lists, queues, deques, sorting, and searching are written manually.
