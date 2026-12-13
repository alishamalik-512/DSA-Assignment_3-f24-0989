#include <iostream>
#include <string>
using namespace std;

const int N = 12;

struct Patient {
    string id;
    string name;
    string details;
    int priority;
};

Patient records[N];

// Generate personalized records
void generateRecords() {
    string names[N] = {
        "Alisha Malik", "Ahmed Khan", "Sara Noor", "Usman Ali",
        "Ayesha Malik", "Hamza Tariq", "Fatima Noor", "Bilal Ahmed",
        "Zain Abbas", "Hira Shah", "Umar Farooq", "Maryam Ali"
    };

    string details[N] = {
        "Road Accident", "Cardiac Emergency", "Minor Injury",
        "Breathing Problem", "Severe Accident", "High Fever",
        "Chest Pain", "Critical Injury", "Minor Accident",
        "Breathing Difficulty", "Severe Bleeding", "Minor Injury"
    };

    for (int i = 0; i < N; i++) {
        int k = i + 1;

        records[i].id = "89";
        records[i].id += char('0' + k / 10);
        records[i].id += char('0' + k % 10);

        records[i].name = names[i];
        records[i].details = details[i];
        records[i].priority = ((k * 11 + 8) % 3) + 1;
    }
}

Patient makeVIP() {
    Patient vip;
    vip.id = "8999";
    vip.name = "VIP Patient";
    vip.details = "Critical Emergency";
    vip.priority = 1;
    return vip;
}

void displayPatient(const Patient &p) {
    cout << "ID: " << p.id
         << " | Name: " << p.name
         << " | Emergency: " << p.details
         << " | Priority: " << p.priority << endl;
}

// ============================================
// PART 1: QUEUE USING SINGLY LINKED LIST
// ============================================

struct QueueNode {
    Patient data;
    QueueNode *next;

    QueueNode(const Patient &p) : data(p), next(NULL) {}
};

class PatientQueue {
private:
    QueueNode *frontNode;
    QueueNode *rearNode;
    int count;

public:
    PatientQueue() : frontNode(NULL), rearNode(NULL), count(0) {}

    bool isEmpty() const {
        return frontNode == NULL;
    }

    void enqueue(const Patient &p) {
        QueueNode *node = new QueueNode(p);

        if (isEmpty())
            frontNode = rearNode = node;
        else {
            rearNode->next = node;
            rearNode = node;
        }

        count++;
    }

    void dequeue() {
        if (isEmpty()) {
            cout << "Queue is empty. Cannot dequeue.\n";
            return;
        }

        QueueNode *temp = frontNode;

        cout << "Removed record: ";
        displayPatient(temp->data);

        frontNode = frontNode->next;

        if (frontNode == NULL)
            rearNode = NULL;

        delete temp;
        count--;
    }

    void front() const {
        if (isEmpty())
            cout << "Front: None (Queue is empty)\n";
        else {
            cout << "Front record: ";
            displayPatient(frontNode->data);
        }
    }

    void showStatus() const {
        if (isEmpty())
            cout << "Front ID: None | Rear ID: None\n";
        else
            cout << "Front ID: " << frontNode->data.id
                 << " | Rear ID: " << rearNode->data.id << endl;

        cout << "Current queue size: " << count << endl;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Queue is empty.\n";
            return;
        }

        QueueNode *temp = frontNode;

        while (temp != NULL) {
            displayPatient(temp->data);
            temp = temp->next;
        }
    }

    ~PatientQueue() {
        while (!isEmpty()) {
            QueueNode *temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
};

void runQueue() {
    cout << "\n===== PART 1: QUEUE USING LINKED LIST =====\n";

    PatientQueue q;

    cout << "\nInserting all 12 records in original order...\n";

    for (int i = 0; i < N; i++)
        q.enqueue(records[i]);

    cout << "\nComplete Queue:\n";
    q.display();

    cout << "\nInitial Queue Status:\n";
    q.showStatus();

    for (int i = 1; i <= 3; i++) {
        cout << "\nDequeue Operation " << i << ":\n";

        q.dequeue();
        q.front();
        q.showStatus();
    }

    cout << "\nQueue after three removals:\n";
    q.display();

    cout << "\nEmpty queue demonstration:\n";

    PatientQueue emptyQueue;
    emptyQueue.dequeue();
}

// ============================================
// PART 2: PRIORITY QUEUE USING SORTED LINKED LIST
// ============================================

struct PriorityNode {
    Patient data;
    PriorityNode *next;

    PriorityNode(const Patient &p) : data(p), next(NULL) {}
};

class PatientPriorityQueue {
private:
    PriorityNode *head;

public:
    PatientPriorityQueue() : head(NULL) {}

    bool isEmpty() const {
        return head == NULL;
    }

    void insert(const Patient &p) {
        PriorityNode *node = new PriorityNode(p);

        if (head == NULL || p.priority < head->data.priority) {
            node->next = head;
            head = node;
        }
        else {
            PriorityNode *temp = head;

            while (temp->next != NULL &&
                   temp->next->data.priority <= p.priority)
                temp = temp->next;

            node->next = temp->next;
            temp->next = node;
        }
    }

    void display() const {
        if (isEmpty()) {
            cout << "Priority Queue is empty.\n";
            return;
        }

        PriorityNode *temp = head;

        while (temp != NULL) {
            displayPatient(temp->data);
            temp = temp->next;
        }
    }

    void serveAll() {
        cout << "\nServing all patients by priority:\n";

        while (!isEmpty()) {
            PriorityNode *temp = head;

            cout << "Served: ";
            displayPatient(temp->data);

            head = head->next;
            delete temp;
        }
    }

    ~PatientPriorityQueue() {
        while (!isEmpty()) {
            PriorityNode *temp = head;
            head = head->next;
            delete temp;
        }
    }
};

void runPriorityQueue() {
    cout << "\n===== PART 2: PRIORITY QUEUE =====\n";

    PatientPriorityQueue pq;

    for (int i = 0; i < N; i++) {
        cout << "\nInserting record " << records[i].id
             << " with priority " << records[i].priority << "\n";

        pq.insert(records[i]);

        cout << "Priority Queue after insertion:\n";
        pq.display();
    }

    pq.serveAll();
}

// ============================================
// PART 3: DEQUE USING DOUBLY LINKED LIST
// ============================================

struct DequeNode {
    Patient data;
    DequeNode *next;
    DequeNode *prev;

    DequeNode(const Patient &p) : data(p), next(NULL), prev(NULL) {}
};

class PatientDeque {
private:
    DequeNode *frontNode;
    DequeNode *rearNode;

public:
    PatientDeque() : frontNode(NULL), rearNode(NULL) {}

    bool isEmpty() const {
        return frontNode == NULL;
    }

    void insertFront(const Patient &p) {
        DequeNode *node = new DequeNode(p);

        if (isEmpty())
            frontNode = rearNode = node;
        else {
            node->next = frontNode;
            frontNode->prev = node;
            frontNode = node;
        }
    }

    void insertRear(const Patient &p) {
        DequeNode *node = new DequeNode(p);

        if (isEmpty())
            frontNode = rearNode = node;
        else {
            rearNode->next = node;
            node->prev = rearNode;
            rearNode = node;
        }
    }

    void deleteFront() {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from front.\n";
            return;
        }

        DequeNode *temp = frontNode;

        cout << "Deleted from front: ";
        displayPatient(temp->data);

        frontNode = frontNode->next;

        if (frontNode == NULL)
            rearNode = NULL;
        else
            frontNode->prev = NULL;

        delete temp;
    }

    void deleteRear() {
        if (isEmpty()) {
            cout << "Deque is empty. Cannot delete from rear.\n";
            return;
        }

        DequeNode *temp = rearNode;

        cout << "Deleted from rear: ";
        displayPatient(temp->data);

        rearNode = rearNode->prev;

        if (rearNode == NULL)
            frontNode = NULL;
        else
            rearNode->next = NULL;

        delete temp;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Deque is empty.\n";
            return;
        }

        DequeNode *temp = frontNode;

        while (temp != NULL) {
            displayPatient(temp->data);
            temp = temp->next;
        }
    }

    ~PatientDeque() {
        while (!isEmpty()) {
            DequeNode *temp = frontNode;
            frontNode = frontNode->next;
            delete temp;
        }
    }
};

void runDeque() {
    cout << "\n===== PART 3: DEQUE IMPLEMENTATION =====\n";

    PatientDeque dq;

    cout << "\nInserting all original records at rear:\n";

    for (int i = 0; i < N; i++) {
        dq.insertRear(records[i]);

        cout << "Deque after inserting " << records[i].id << ":\n";
        dq.display();
    }

    Patient vip = makeVIP();

    cout << "\nInserting VIP record at front:\n";
    dq.insertFront(vip);
    dq.display();

    cout << "\nRemoving most recently arrived original record from rear:\n";
    dq.deleteRear();
    dq.display();

    cout << "\nDemonstrating deletion from front:\n";
    dq.deleteFront();
    dq.display();

    cout << "\nDemonstrating insertion at rear:\n";
    dq.insertRear(records[N - 1]);
    dq.display();

    cout << "\nDemonstrating insertion at front:\n";
    dq.insertFront(vip);
    dq.display();

    cout << "\nDemonstrating deletion from rear:\n";
    dq.deleteRear();
    dq.display();
}

// ============================================
// PART 4: LINEAR SEARCH AND BINARY SEARCH
// ============================================

void linearSearch(const string &target) {
    int comparisons = 0;
    bool found = false;

    cout << "\nLinear Search for ID: " << target << "\n";

    for (int i = 0; i < N; i++) {
        comparisons++;

        if (records[i].id == target) {
            cout << "Record found: ";
            displayPatient(records[i]);
            found = true;
            break;
        }
    }

    if (!found)
        cout << "Record not found.\n";

    cout << "Comparisons: " << comparisons << endl;
}

void bubbleSort() {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - i - 1; j++) {
            if (records[j].id > records[j + 1].id) {
                Patient temp = records[j];
                records[j] = records[j + 1];
                records[j + 1] = temp;
            }
        }
    }
}

void binarySearch(const string &target) {
    int low = 0;
    int high = N - 1;
    int comparisons = 0;
    bool found = false;

    cout << "\nBinary Search for ID: " << target << "\n";

    while (low <= high) {
        int mid = (low + high) / 2;

        cout << "Low = " << low
             << ", Mid = " << mid
             << ", High = " << high << endl;

        comparisons++;

        if (records[mid].id == target) {
            cout << "Record found: ";
            displayPatient(records[mid]);
            found = true;
            break;
        }
        else if (records[mid].id < target)
            low = mid + 1;
        else
            high = mid - 1;
    }

    if (!found)
        cout << "Record not found.\n";

    cout << "Comparisons: " << comparisons << endl;
}

void runSearching() {
    cout << "\n===== PART 4: SEARCHING =====\n";

    generateRecords();

    cout << "\nA. LINEAR SEARCH IN ORIGINAL ARRAY\n";

    linearSearch("8906");
    linearSearch("8900");

    cout << "\nB. BINARY SEARCH IN SORTED ARRAY\n";

    bubbleSort();

    cout << "\nArray after sorting in ascending order:\n";

    for (int i = 0; i < N; i++)
        cout << records[i].id << " ";

    cout << endl;

    binarySearch("8906");
    binarySearch("8900");
}

// ============================================
// MAIN MENU
// ============================================

int main() {
    generateRecords();

    cout << "====================================================\n";
    cout << "       DATA STRUCTURES AND ALGORITHMS\n";
    cout << "                  ASSIGNMENT 3\n";
    cout << "       EMERGENCY AMBULANCE DISPATCH SYSTEM\n";
    cout << "Student Name: Alisha Malik\n";
    cout << "Roll Number : F24-0989\n";
    cout << "Total Records: 12\n";
    cout << "====================================================\n";

    int choice;

    do {
        cout << "\n=============== MAIN MENU ===============\n";
        cout << "1. Queue Using Linked List\n";
        cout << "2. Priority Queue Using Sorted Linked List\n";
        cout << "3. Deque Using Doubly Linked List\n";
        cout << "4. Linear Search and Binary Search\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                runQueue();
                break;

            case 2:
                runPriorityQueue();
                break;

            case 3:
                runDeque();
                break;

            case 4:
                runSearching();
                break;

            case 0:
                cout << "\nProgram ended. Thank you!\n";
                break;

            default:
                cout << "\nInvalid choice. Please select 0 to 4.\n";
        }

    } while (choice != 0);

    return 0;
}
