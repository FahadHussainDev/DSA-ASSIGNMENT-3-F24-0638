# Assignment 3 — Library Book Request System

- **Student Name:** Fahad Hussain
- **Roll Number:** F24-0638
- **Section:** C
- **University:** University of Haripur
- **Department:** Information Technology
- **Course:** Data Structures and Algorithms
- **Assigned System (U = 8):** Library Book Request System
- **Language:** C++17 (custom implementations only — no STL containers or built-in sort/search)

## Project Description

A menu-driven C++ application simulating a university **Library Book Request System** using personalized records derived from roll number `F24-0638` (`RR = 38`, `T = 3`, `U = 8`, `N = 11`). It prints a mandatory identification banner with the live system date and time on every startup and implements all four required practical modules from scratch.

## Implemented Features & Data Structures

1. **Queue (Singly Linked List — FIFO):** `enqueue()`, `dequeue()`, `front()`, `isEmpty()`, `display()`, front/rear/size tracking after each dequeue, and empty-queue underflow handling.
2. **Priority Queue (Sorted Singly Linked List — Stable):** Ascending priority order (`1` highest, `2` medium, `3` normal) using stable insertion so equal-priority records preserve arrival order; displays queue after every insertion and prints complete serving order.
3. **Deque (Doubly Linked List):** `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `display()`, VIP record `3899` inserted at front, rear deletion, and operations from both ends.
4. **Searching & Sorting (Arrays):** Manual **Linear Search** and manual **Bubble Sort + Binary Search** for existing ID `3806` and missing ID `3800`, with comparison counts and `low`/`mid`/`high` displayed at every binary search iteration.
5. **Interactive Runtime Menus:** Pre-loaded sub-menus let you insert, serve, delete, and search custom records at runtime.

## Compilation Instructions

From inside the `Assignment3/` folder:

```bash
g++ -std=c++17 Source_Code/Assignment3.cpp -o Assignment3
```

*(Optional warning check: `g++ -std=c++17 -Wall -Wextra Source_Code/Assignment3.cpp -o Assignment3`)*

## Running Instructions

- **Windows (PowerShell / CMD):**
  ```powershell
  .\Assignment3.exe
  ```
- **Ubuntu / Linux / macOS:**
  ```bash
  ./Assignment3
  ```

Select **Option 6** in the main menu to run the complete practical demonstration across Parts 1–4, or choose Options 1–5 and 7–10 for individual tasks and runtime testing.

## Folder Structure

```text
Assignment3/
├── README.md
├── Source_Code/
│   └── Assignment3.cpp
├── Screenshots/
│   ├── Queue/
│   ├── Priority_Queue/
│   ├── Deque/
│   └── Searching/
└── Report/
    ├── Assignment3_Report.pdf
    └── Assignment3_Explanation.md
```
