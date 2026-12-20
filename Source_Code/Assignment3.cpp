// ============================================================================
// UNIVERSITY OF HARIPUR | DEPARTMENT OF INFORMATION TECHNOLOGY
// DATA STRUCTURES AND ALGORITHMS - ASSIGNMENT 3
// Assigned System : Library Book Request System (U = 8)
// Student Name    : Fahad Hussain
// Roll Number     : F24-0638
// Section         : C
// Language        : C++ (No STL containers or built-in sorting/searching)
// ============================================================================

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <limits>

using namespace std;

// --------------------- STUDENT & PERSONALIZED CONSTANTS ---------------------
const string STUDENT_NAME = "Fahad Hussain";
const string ROLL_NUMBER  = "F24-0638";
const string SECTION      = "C";

const int RR = 38;                  // Last two digits of F24-0638
const int T  = RR / 10;             // Tens digit = 3
const int U  = RR % 10;             // Units digit = 8
const int N  = 8 + (RR % 5);        // Total records = 8 + 3 = 11

// Helper to convert integer k to two-digit string (e.g., 6 -> "06")
string toTwoDigits(int num) {
    string s = "";
    if (num < 10) {
        s += "0";
    }
    s += to_string(num);
    return s;
}

// Compute personalized priority using the exact assignment formula:
// Priority(k) = ((k * (U + 2) + T) mod 3) + 1
// 1 = Highest, 2 = Medium, 3 = Normal
int computePriority(int k) {
    return ((k * (U + 2) + T) % 3) + 1;
}

// Priority text label for readable output
string priorityLabel(int p) {
    if (p == 1) return "Highest";
    if (p == 2) return "Medium";
    return "Normal";
}

// Clear invalid cin input safely so the menu never enters an infinite loop
void clearBadInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Read a validated integer within [minVal, maxVal]
int readIntInRange(const string& prompt, int minVal, int maxVal) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val && val >= minVal && val <= maxVal) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return val;
        }
        cout << "Invalid input. Please enter a number between "
             << minVal << " and " << maxVal << ".\n";
        clearBadInput();
    }
}

// Read a non-empty line of text
string readNonEmptyLine(const string& prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (!line.empty()) {
            return line;
        }
        cout << "Input cannot be empty. Please try again.\n";
    }
}

// ------------------------ MANDATORY PROGRAM BANNER --------------------------
void displayBanner() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    cout << "\n========================================================\n";
    cout << "             DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                    ASSIGNMENT 3\n\n";
    cout << "Student Name : " << STUDENT_NAME << "\n";
    cout << "Roll Number  : " << ROLL_NUMBER << "\n";
    cout << "Section      : " << SECTION << "\n";
    cout << "Date         : " << put_time(localTime, "%Y-%m-%d") << "\n";
    cout << "Time         : " << put_time(localTime, "%H:%M:%S") << "\n\n";
    cout << "========================================================\n";
}

// -------------------------- RECORD DATA STRUCTURE ---------------------------
struct BookRequest {
    string id;        // Format: RR + two-digit sequence (e.g., "3801")
    string name;      // Student / requester full name
    string bookTitle; // Requested book title
    string details;   // Relevant library request details
    int priority;     // 1 = Highest, 2 = Medium, 3 = Normal
};

void printRecord(const BookRequest& r) {
    cout << "[" << r.id << "] "
         << r.name
         << " | Book: " << r.bookTitle
         << " | Details: " << r.details
         << " | Priority: " << r.priority << " (" << priorityLabel(r.priority) << ")\n";
}

// Generate the 11 personalized Library Book Request records
void generateRecords(BookRequest records[]) {
    const string names[N] = {
        STUDENT_NAME,
        "Ayesha Khan",
        "Ali Raza",
        "Sara Ahmed",
        "Usman Shah",
        "Hira Noor",
        "Bilal Ahmad",
        "Zainab Ali",
        "Hamza Malik",
        "Maryam Iqbal",
        "Danish Khan"
    };

    const string books[N] = {
        "Data Structures and Algorithms in C++",
        "Operating System Concepts",
        "Computer Networking: A Top-Down Approach",
        "Database System Concepts",
        "Clean Code",
        "C++ Primer",
        "Introduction to Algorithms",
        "Artificial Intelligence: A Modern Approach",
        "Computer Organization and Design",
        "Software Engineering",
        "Discrete Mathematics and Its Applications"
    };

    const string requestDetails[N] = {
        "7-day issue (Midterm project reference)",
        "14-day issue (Course textbook)",
        "Urgent 3-day issue (Lab quiz prep)",
        "7-day renewal (FYP schema design)",
        "14-day issue (Coding standards study)",
        "Urgent 2-day issue (Exam revision)",
        "7-day issue (Assignment research)",
        "14-day issue (Semester reading)",
        "Urgent 3-day issue (Architecture lab)",
        "7-day renewal (SRS documentation)",
        "14-day issue (Logic proofs practice)"
    };

    for (int i = 0; i < N; i++) {
        int k = i + 1;
        records[i].id        = toTwoDigits(RR) + toTwoDigits(k);
        records[i].name      = names[i];
        records[i].bookTitle = books[i];
        records[i].details   = requestDetails[i];
        records[i].priority  = computePriority(k);
    }
}

BookRequest makeVipRecord() {
    BookRequest vip;
    vip.id        = toTwoDigits(RR) + "99"; // 3899
    vip.name      = STUDENT_NAME + " (VIP)";
    vip.bookTitle = "Algorithms Unlocked (Reserved Edition)";
    vip.details   = "VIP priority hold - Faculty recommended";
    vip.priority  = 1;
    return vip;
}

BookRequest readCustomRecord() {
    BookRequest r;
    r.id        = readNonEmptyLine("Enter Record ID (e.g., 3812): ");
    r.name      = readNonEmptyLine("Enter Requester Name: ");
    r.bookTitle = readNonEmptyLine("Enter Book Title: ");
    r.details   = readNonEmptyLine("Enter Request Details: ");
    r.priority  = readIntInRange("Enter Priority (1=Highest, 2=Medium, 3=Normal): ", 1, 3);
    return r;
}

// ============================================================================
// PART 1: QUEUE USING A SINGLY LINKED LIST (FIFO)
// ============================================================================
class LinkedQueue {
private:
    struct Node {
        BookRequest data;
        Node* next;
        Node(const BookRequest& r) : data(r), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    LinkedQueue() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    ~LinkedQueue() {
        while (!isEmpty()) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return count;
    }

    // Insert a new request at the rear of the queue (O(1))
    void enqueue(const BookRequest& r) {
        Node* newNode = new Node(r);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    // Remove and return status for front request (O(1))
    bool dequeue(BookRequest& removed) {
        if (isEmpty()) {
            cout << "  [Queue Underflow] Queue is empty! Cannot dequeue.\n";
            return false;
        }
        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (frontNode == nullptr) {
            rearNode = nullptr; // Queue became empty
        }
        delete temp;
        count--;
        return true;
    }

    // Display the front record without removing it (O(1))
    bool front(BookRequest& out) const {
        if (isEmpty()) {
            return false;
        }
        out = frontNode->data;
        return true;
    }

    void displayFrontRearAndSize() const {
        if (isEmpty()) {
            cout << "  Front : [NONE - Queue is empty]\n";
            cout << "  Rear  : [NONE - Queue is empty]\n";
        } else {
            cout << "  Front : ";
            printRecord(frontNode->data);
            cout << "  Rear  : ";
            printRecord(rearNode->data);
        }
        cout << "  Current Queue Size : " << count << "\n";
    }

    void display() const {
        cout << "\n--- Queue Contents (Front -> Rear) | Size: " << count << " ---\n";
        if (isEmpty()) {
            cout << "  [Queue is EMPTY]\n";
            return;
        }
        Node* curr = frontNode;
        int pos = 1;
        while (curr != nullptr) {
            cout << "  " << setw(2) << pos++ << ". ";
            printRecord(curr->data);
            curr = curr->next;
        }
    }
};

// ============================================================================
// PART 2: PRIORITY QUEUE USING A SORTED SINGLY LINKED LIST (STABLE FIFO)
// ============================================================================
class SortedPriorityQueue {
private:
    struct Node {
        BookRequest data;
        Node* next;
        Node(const BookRequest& r) : data(r), next(nullptr) {}
    };

    Node* head;
    int count;

public:
    SortedPriorityQueue() : head(nullptr), count(0) {}

    ~SortedPriorityQueue() {
        while (head != nullptr) {
            Node* temp = head;
            head = head->next;
            delete temp;
        }
        count = 0;
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    // Stable insertion: ascending priority (1 before 2 before 3).
    // Uses '<=' while scanning so a newly arrived record is placed AFTER
    // all existing records of the SAME priority (preserving FIFO arrival order).
    void insert(const BookRequest& r) {
        Node* newNode = new Node(r);
        if (head == nullptr || r.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* curr = head;
            while (curr->next != nullptr &&
                   curr->next->data.priority <= r.priority) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
        count++;
    }

    // Serve (remove) the highest-priority record from the head (O(1))
    bool serve(BookRequest& served) {
        if (isEmpty()) {
            cout << "  [Priority Queue Underflow] Queue is empty! Nothing to serve.\n";
            return false;
        }
        Node* temp = head;
        served = temp->data;
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    void display() const {
        cout << "  Priority Queue (Head -> Tail) | Size: " << count << "\n";
        if (isEmpty()) {
            cout << "    [Priority Queue is EMPTY]\n";
            return;
        }
        Node* curr = head;
        int pos = 1;
        while (curr != nullptr) {
            cout << "    " << setw(2) << pos++ << ". ";
            printRecord(curr->data);
            curr = curr->next;
        }
    }
};

// ============================================================================
// PART 3: DEQUE USING A DOUBLY LINKED LIST
// ============================================================================
class LinkedDeque {
private:
    struct Node {
        BookRequest data;
        Node* prev;
        Node* next;
        Node(const BookRequest& r) : data(r), prev(nullptr), next(nullptr) {}
    };

    Node* frontNode;
    Node* rearNode;
    int count;

public:
    LinkedDeque() : frontNode(nullptr), rearNode(nullptr), count(0) {}

    ~LinkedDeque() {
        while (frontNode != nullptr) {
            Node* temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
        rearNode = nullptr;
        count = 0;
    }

    bool isEmpty() const {
        return frontNode == nullptr;
    }

    int size() const {
        return count;
    }

    void insertFront(const BookRequest& r) {
        Node* newNode = new Node(r);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->next = frontNode;
            frontNode->prev = newNode;
            frontNode = newNode;
        }
        count++;
    }

    void insertRear(const BookRequest& r) {
        Node* newNode = new Node(r);
        if (isEmpty()) {
            frontNode = rearNode = newNode;
        } else {
            newNode->prev = rearNode;
            rearNode->next = newNode;
            rearNode = newNode;
        }
        count++;
    }

    bool deleteFront(BookRequest& removed) {
        if (isEmpty()) {
            cout << "  [Deque Underflow] Deque is empty! Cannot delete from front.\n";
            return false;
        }
        Node* temp = frontNode;
        removed = temp->data;
        frontNode = frontNode->next;
        if (frontNode != nullptr) {
            frontNode->prev = nullptr;
        } else {
            rearNode = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool deleteRear(BookRequest& removed) {
        if (isEmpty()) {
            cout << "  [Deque Underflow] Deque is empty! Cannot delete from rear.\n";
            return false;
        }
        Node* temp = rearNode;
        removed = temp->data;
        rearNode = rearNode->prev;
        if (rearNode != nullptr) {
            rearNode->next = nullptr;
        } else {
            frontNode = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    void display() const {
        cout << "  Deque (Front <-> Rear) | Size: " << count << "\n";
        if (isEmpty()) {
            cout << "    [Deque is EMPTY]\n";
            return;
        }
        Node* curr = frontNode;
        int pos = 1;
        while (curr != nullptr) {
            cout << "    " << setw(2) << pos++ << ". ";
            printRecord(curr->data);
            curr = curr->next;
        }
    }
};

// ============================================================================
// PART 4: LINEAR SEARCH, MANUAL SORT (BUBBLE SORT), AND BINARY SEARCH
// ============================================================================
int linearSearch(const BookRequest arr[], int size, const string& targetId, int& foundIndex) {
    int comparisons = 0;
    foundIndex = -1;
    for (int i = 0; i < size; i++) {
        comparisons++;
        if (arr[i].id == targetId) {
            foundIndex = i;
            break;
        }
    }
    return comparisons;
}

// Manual Bubble Sort (ascending order by Record ID) with early-exit flag
void bubbleSortById(BookRequest arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j].id > arr[j + 1].id) {
                BookRequest temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

// Manual Binary Search on array sorted ascending by Record ID
int binarySearch(const BookRequest arr[], int size, const string& targetId, int& foundIndex) {
    int low = 0;
    int high = size - 1;
    int comparisons = 0;
    int iteration = 0;
    foundIndex = -1;

    while (low <= high) {
        iteration++;
        int mid = low + (high - low) / 2;
        comparisons++;
        cout << "    Iteration " << iteration
             << ": low = " << low
             << ", mid = " << mid
             << ", high = " << high
             << " | Checking ID = " << arr[mid].id << "\n";

        if (arr[mid].id == targetId) {
            foundIndex = mid;
            break;
        } else if (arr[mid].id < targetId) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return comparisons;
}

// ============================================================================
// PRACTICAL DEMONSTRATION FUNCTIONS (EXACT ASSIGNMENT 3 WORKFLOW)
// ============================================================================
void displayPersonalizedInfo(const BookRequest records[]) {
    string existingId = toTwoDigits(RR) + toTwoDigits((RR % N) + 1);
    string missingId  = toTwoDigits(RR) + "00";

    cout << "\n========== PERSONALIZED PARAMETERS ==========\n";
    cout << "RR = " << RR << ", T = " << T << ", U = " << U << "\n";
    cout << "Assigned System : Library Book Request System (U = 8)\n";
    cout << "N = 8 + (38 mod 5) = " << N << " records\n";
    cout << "Priority Formula: ((k * (U + 2) + T) mod 3) + 1 = ((k * 10 + 3) mod 3) + 1\n";
    cout << "VIP Record ID   : " << toTwoDigits(RR) << "99 (Priority 1)\n";
    cout << "Existing Search : " << existingId << " (38 + ((38 mod 11) + 1))\n";
    cout << "Missing Search  : " << missingId << " (38 + 00)\n";

    cout << "\n--- Generated " << N << " Library Book Request Records ---\n";
    for (int i = 0; i < N; i++) {
        cout << "  " << setw(2) << (i + 1) << ". ";
        printRecord(records[i]);
    }
}

void runQueueDemo(const BookRequest records[]) {
    cout << "\n========================================================\n";
    cout << "PART 1: QUEUE USING SINGLY LINKED LIST (FIFO)\n";
    cout << "========================================================\n";

    LinkedQueue q;
    cout << "\n[Step 1] Enqueueing all " << N << " records in original order...\n";
    for (int i = 0; i < N; i++) {
        q.enqueue(records[i]);
    }

    cout << "\n[Step 2] Complete Queue after inserting all " << N << " records:";
    q.display();

    cout << "\n[Step 3 & 4] Dequeueing the first 3 records one by one:\n";
    BookRequest removed;
    for (int i = 1; i <= 3; i++) {
        cout << "\nDequeue #" << i << ":\n";
        if (q.dequeue(removed)) {
            cout << "  Dequeued : ";
            printRecord(removed);
        }
        q.displayFrontRearAndSize();
    }

    cout << "\n[Step 5] Emptying remaining records to demonstrate empty-queue behavior...\n";
    while (!q.isEmpty()) {
        if (q.dequeue(removed)) {
            cout << "  Dequeued : " << removed.id << " (" << removed.name << ")\n";
        }
    }
    cout << "\nStatus after emptying queue:\n";
    q.displayFrontRearAndSize();
    q.display();

    cout << "\n[Step 6] Attempting dequeue() on an empty queue:\n";
    q.dequeue(removed);
}

void runPriorityQueueDemo(const BookRequest records[]) {
    cout << "\n========================================================\n";
    cout << "PART 2: PRIORITY QUEUE USING SORTED SINGLY LINKED LIST\n";
    cout << "========================================================\n";

    SortedPriorityQueue pq;
    cout << "\nInserting all " << N << " records individually (stable ascending priority):\n";
    for (int i = 0; i < N; i++) {
        cout << "\n[Insert #" << (i + 1) << "] ";
        printRecord(records[i]);
        pq.insert(records[i]);
        pq.display();
    }

    cout << "\n--- Serving All Records One by One (Complete Serving Order) ---\n";
    BookRequest served;
    int order = 1;
    while (pq.serve(served)) {
        cout << "  Served #" << setw(2) << order++ << ": ";
        printRecord(served);
    }

    cout << "\nAttempting serve() on empty priority queue:\n";
    pq.serve(served);
}

void runDequeDemo(const BookRequest records[]) {
    cout << "\n========================================================\n";
    cout << "PART 3: DEQUE USING DOUBLY LINKED LIST\n";
    cout << "========================================================\n";

    LinkedDeque dq;
    cout << "\n[Step 1] Inserting all " << N << " original records at the REAR:\n";
    for (int i = 0; i < N; i++) {
        cout << "\n-> insertRear(" << records[i].id << " - " << records[i].name << "):\n";
        dq.insertRear(records[i]);
        dq.display();
    }

    BookRequest vip = makeVipRecord();
    cout << "\n[Step 2] Inserting VIP record at the FRONT:\n";
    cout << "-> insertFront(" << vip.id << " - " << vip.name << "):\n";
    dq.insertFront(vip);
    dq.display();

    BookRequest removed;
    cout << "\n[Step 3] Deleting most recently arrived original record from the REAR:\n";
    if (dq.deleteRear(removed)) {
        cout << "  Deleted from Rear : ";
        printRecord(removed);
    }
    dq.display();

    cout << "\n[Step 4] Additional demonstration of insert/delete from BOTH ends:\n";
    cout << "\n-> deleteFront() (serving VIP from front):\n";
    if (dq.deleteFront(removed)) {
        cout << "  Deleted from Front: ";
        printRecord(removed);
    }
    dq.display();

    cout << "\n-> insertFront(" << vip.id << ") again:\n";
    dq.insertFront(vip);
    dq.display();

    cout << "\n-> insertRear(" << records[N - 1].id << ") again:\n";
    dq.insertRear(records[N - 1]);
    dq.display();

    cout << "\n-> deleteFront() and deleteRear():\n";
    if (dq.deleteFront(removed)) {
        cout << "  Deleted from Front: ";
        printRecord(removed);
    }
    dq.display();
    if (dq.deleteRear(removed)) {
        cout << "  Deleted from Rear : ";
        printRecord(removed);
    }
    dq.display();
}

void runSearchingDemo(const BookRequest records[]) {
    cout << "\n========================================================\n";
    cout << "PART 4: LINEAR SEARCH AND BINARY SEARCH\n";
    cout << "========================================================\n";

    string existingId = toTwoDigits(RR) + toTwoDigits((RR % N) + 1); // 3806
    string missingId  = toTwoDigits(RR) + "00";                      // 3800

    BookRequest workArr[N];
    for (int i = 0; i < N; i++) {
        workArr[i] = records[i];
    }

    cout << "\nSearch Targets -> Existing ID: " << existingId
         << " | Missing ID: " << missingId << "\n";

    // A. Linear Search
    cout << "\n--- A. Linear Search (Original Array) ---\n";
    int idx = -1;
    int comps = linearSearch(workArr, N, existingId, idx);
    cout << "  Search ID " << existingId << ": "
         << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Comparisons: " << comps << "\n";
    if (idx != -1) {
        cout << "    Record: ";
        printRecord(workArr[idx]);
    }

    comps = linearSearch(workArr, N, missingId, idx);
    cout << "  Search ID " << missingId << ": "
         << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Comparisons: " << comps << "\n";

    // B. Sort manually then Binary Search
    cout << "\n--- B. Sorting Array Using Manual Bubble Sort (Ascending by ID) ---\n";
    bubbleSortById(workArr, N);
    for (int i = 0; i < N; i++) {
        cout << "  [" << setw(2) << i << "] ";
        printRecord(workArr[i]);
    }

    cout << "\n--- C. Binary Search (Sorted Array) ---\n";
    cout << "  Searching for Existing ID: " << existingId << "\n";
    comps = binarySearch(workArr, N, existingId, idx);
    cout << "  Result: "
         << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Total Comparisons: " << comps << "\n";
    if (idx != -1) {
        cout << "    Record: ";
        printRecord(workArr[idx]);
    }

    cout << "\n  Searching for Missing ID: " << missingId << "\n";
    comps = binarySearch(workArr, N, missingId, idx);
    cout << "  Result: "
         << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Total Comparisons: " << comps << "\n";
}

// ============================================================================
// INTERACTIVE SUB-MENUS (RUNTIME OPERATIONS)
// ============================================================================
void interactiveQueueMenu(const BookRequest records[]) {
    LinkedQueue q;
    for (int i = 0; i < N; i++) q.enqueue(records[i]);

    while (true) {
        cout << "\n--- Interactive Queue Menu (Pre-loaded with 11 records) ---\n";
        cout << "1. Enqueue a custom book request\n";
        cout << "2. Dequeue front request\n";
        cout << "3. View Front, Rear & Size\n";
        cout << "4. Display full queue\n";
        cout << "0. Back to main menu\n";
        int ch = readIntInRange("Choice: ", 0, 4);
        if (ch == 0) break;

        if (ch == 1) {
            BookRequest r = readCustomRecord();
            q.enqueue(r);
            cout << "Enqueued successfully.\n";
        } else if (ch == 2) {
            BookRequest rem;
            if (q.dequeue(rem)) {
                cout << "Dequeued: ";
                printRecord(rem);
            }
            q.displayFrontRearAndSize();
        } else if (ch == 3) {
            q.displayFrontRearAndSize();
        } else if (ch == 4) {
            q.display();
        }
    }
}

void interactivePriorityQueueMenu(const BookRequest records[]) {
    SortedPriorityQueue pq;
    for (int i = 0; i < N; i++) pq.insert(records[i]);

    while (true) {
        cout << "\n--- Interactive Priority Queue Menu ---\n";
        cout << "1. Insert a custom book request\n";
        cout << "2. Serve highest-priority request\n";
        cout << "3. Display priority queue\n";
        cout << "0. Back to main menu\n";
        int ch = readIntInRange("Choice: ", 0, 3);
        if (ch == 0) break;

        if (ch == 1) {
            BookRequest r = readCustomRecord();
            pq.insert(r);
            cout << "Inserted successfully.\n";
            pq.display();
        } else if (ch == 2) {
            BookRequest served;
            if (pq.serve(served)) {
                cout << "Served: ";
                printRecord(served);
            }
        } else if (ch == 3) {
            pq.display();
        }
    }
}

void interactiveDequeMenu(const BookRequest records[]) {
    LinkedDeque dq;
    for (int i = 0; i < N; i++) dq.insertRear(records[i]);

    while (true) {
        cout << "\n--- Interactive Deque Menu ---\n";
        cout << "1. Insert at Front\n";
        cout << "2. Insert at Rear\n";
        cout << "3. Delete from Front\n";
        cout << "4. Delete from Rear\n";
        cout << "5. Display deque\n";
        cout << "0. Back to main menu\n";
        int ch = readIntInRange("Choice: ", 0, 5);
        if (ch == 0) break;

        BookRequest r;
        if (ch == 1) {
            r = readCustomRecord();
            dq.insertFront(r);
            dq.display();
        } else if (ch == 2) {
            r = readCustomRecord();
            dq.insertRear(r);
            dq.display();
        } else if (ch == 3) {
            if (dq.deleteFront(r)) {
                cout << "Deleted Front: ";
                printRecord(r);
            }
            dq.display();
        } else if (ch == 4) {
            if (dq.deleteRear(r)) {
                cout << "Deleted Rear: ";
                printRecord(r);
            }
            dq.display();
        } else if (ch == 5) {
            dq.display();
        }
    }
}

void interactiveSearchMenu(const BookRequest records[]) {
    BookRequest sortedArr[N];
    for (int i = 0; i < N; i++) sortedArr[i] = records[i];
    bubbleSortById(sortedArr, N);

    string targetId = readNonEmptyLine("Enter Record ID to search (e.g., 3806 or 3800): ");
    int idx = -1;
    cout << "\n[Linear Search]\n";
    int lComps = linearSearch(records, N, targetId, idx);
    cout << "  Result: " << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Comparisons: " << lComps << "\n";

    cout << "\n[Binary Search on Sorted Array]\n";
    int bComps = binarySearch(sortedArr, N, targetId, idx);
    cout << "  Result: " << (idx != -1 ? "FOUND at index " + to_string(idx) : "NOT FOUND")
         << " | Comparisons: " << bComps << "\n";
}

// ============================================================================
// MAIN FUNCTION
// ============================================================================
int main() {
    displayBanner();

    BookRequest records[N];
    generateRecords(records);

    while (true) {
        cout << "\n========================================================\n";
        cout << "  LIBRARY BOOK REQUEST SYSTEM - MAIN MENU (U = 8)\n";
        cout << "========================================================\n";
        cout << "  1. Show Personalized Parameters & 11 Records\n";
        cout << "  2. Run Part 1 Demo: Queue (Singly Linked List)\n";
        cout << "  3. Run Part 2 Demo: Priority Queue (Sorted Linked List)\n";
        cout << "  4. Run Part 3 Demo: Deque (Doubly Linked List)\n";
        cout << "  5. Run Part 4 Demo: Linear & Binary Search\n";
        cout << "  6. Run COMPLETE Practical Demo (All Parts 1-4)\n";
        cout << "  7. Interactive Queue Operations\n";
        cout << "  8. Interactive Priority Queue Operations\n";
        cout << "  9. Interactive Deque Operations\n";
        cout << " 10. Search Custom Record ID\n";
        cout << "  0. Exit\n";
        cout << "========================================================\n";

        int choice = readIntInRange("Select an option (0-10): ", 0, 10);

        switch (choice) {
            case 1: displayPersonalizedInfo(records); break;
            case 2: runQueueDemo(records); break;
            case 3: runPriorityQueueDemo(records); break;
            case 4: runDequeDemo(records); break;
            case 5: runSearchingDemo(records); break;
            case 6:
                displayPersonalizedInfo(records);
                runQueueDemo(records);
                runPriorityQueueDemo(records);
                runDequeDemo(records);
                runSearchingDemo(records);
                break;
            case 7: interactiveQueueMenu(records); break;
            case 8: interactivePriorityQueueMenu(records); break;
            case 9: interactiveDequeMenu(records); break;
            case 10: interactiveSearchMenu(records); break;
            case 0:
                cout << "\nExiting Library Book Request System. Goodbye!\n";
                return 0;
        }
    }
}
