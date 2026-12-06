#include <iostream>
#include <string>
#include <queue>
#include <algorithm>

using namespace std;

// Node for Singly Linked List
struct Student {
    int rollNo;
    string name;
    float marks;
    string course;
    Student* next;

    Student(int r, string n, float m, string c)
        : rollNo(r), name(n), marks(m), course(c), next(nullptr) {}
};

// Structure for Support Ticket Queue
struct SupportTicket {
    int rollNo;
    string query;
};

class StudentRecordSystem {
private:
    Student* head;
    queue<SupportTicket> ticketQueue; // (a) FIFO Queue for student queries

public:
    StudentRecordSystem() : head(nullptr) {}

    ~StudentRecordSystem() {
        while (head != nullptr) {
            Student* temp = head;
            head = head->next;
            delete temp;
        }
    }

    // Insert a new student at the end of the linked list
    void insertStudent(int rollNo, string name, float marks, string course) {
        if (searchNode(rollNo) != nullptr) {
            cout << "Error: Student with Roll No " << rollNo << " already exists.\n";
            return;
        }

        Student* newNode = new Student(rollNo, name, marks, course);
        if (head == nullptr) {
            head = newNode;
        } else {
            Student* temp = head;
            while (temp->next != nullptr) {
                temp = temp->next;
            }
            temp->next = newNode;
        }
        cout << "Student record added successfully.\n";
    }

    // Helper function to find a node by roll number
    Student* searchNode(int rollNo) {
        Student* temp = head;
        while (temp != nullptr) {
            if (temp->rollNo == rollNo) return temp;
            temp = temp->next;
        }
        return nullptr;
    }

    // Search and display a student by roll number
    void searchStudent(int rollNo) {
        Student* s = searchNode(rollNo);
        if (s != nullptr) {
            cout << "\n--- Student Found ---\n";
            cout << "Roll No: " << s->rollNo << " | Name: " << s->name
                 << " | Marks: " << s->marks << " | Course: " << s->course << "\n";
        } else {
            cout << "Student with Roll No " << rollNo << " not found.\n";
        }
    }

    // Delete a student by roll number
    void deleteStudent(int rollNo) {
        if (head == nullptr) {
            cout << "Record list is empty.\n";
            return;
        }

        if (head->rollNo == rollNo) {
            Student* temp = head;
            head = head->next;
            delete temp;
            cout << "Student record deleted.\n";
            return;
        }

        Student* curr = head;
        while (curr->next != nullptr && curr->next->rollNo != rollNo) {
            curr = curr->next;
        }

        if (curr->next == nullptr) {
            cout << "Student with Roll No " << rollNo << " not found.\n";
        } else {
            Student* temp = curr->next;
            curr->next = temp->next;
            delete temp;
            cout << "Student record deleted.\n";
        }
    }

    // Display all student records
    void displayAll() {
        if (head == nullptr) {
            cout << "\nNo student records available.\n";
            return;
        }

        cout << "\n--- Student Records ---\n";
        Student* temp = head;
        while (temp != nullptr) {
            cout << "Roll No: " << temp->rollNo << " | Name: " << temp->name
                 << " | Marks: " << temp->marks << " | Course: " << temp->course << "\n";
            temp = temp->next;
        }
    }

    // Helper to swap data between two nodes
    void swapData(Student* a, Student* b) {
        swap(a->rollNo, b->rollNo);
        swap(a->name, b->name);
        swap(a->marks, b->marks);
        swap(a->course, b->course);
    }

    // (b) Bubble Sort by Marks (Descending - highest first)
    void sortByMarks() {
        if (head == nullptr || head->next == nullptr) return;

        bool swapped;
        do {
            swapped = false;
            Student* curr = head;
            while (curr->next != nullptr) {
                if (curr->marks < curr->next->marks) {
                    swapData(curr, curr->next);
                    swapped = true;
                }
                curr = curr->next;
            }
        } while (swapped);

        cout << "Records sorted by marks (highest to lowest).\n";
        displayAll();
    }

    // (b) Bubble Sort by Name (Alphabetical A-Z)
    void sortByName() {
        if (head == nullptr || head->next == nullptr) return;

        bool swapped;
        do {
            swapped = false;
            Student* curr = head;
            while (curr->next != nullptr) {
                if (curr->name > curr->next->name) {
                    swapData(curr, curr->next);
                    swapped = true;
                }
                curr = curr->next;
            }
        } while (swapped);

        cout << "Records sorted alphabetically by name.\n";
        displayAll();
    }

    // (a) Add a support ticket to the queue
    void raiseTicket(int rollNo, string query) {
        ticketQueue.push({rollNo, query});
        cout << "Support ticket added to queue.\n";
    }

    // (a) Resolve the oldest support ticket (FIFO)
    void resolveTicket() {
        if (ticketQueue.empty()) {
            cout << "No pending support tickets.\n";
            return;
        }
        SupportTicket t = ticketQueue.front();
        ticketQueue.pop();
        cout << "\n--- Resolving Ticket ---\n";
        cout << "Roll No: " << t.rollNo << "\nQuery: " << t.query << "\nStatus: Resolved.\n";
    }

    // (a) View pending ticket count
    void viewTicketCount() {
        cout << "Pending support tickets: " << ticketQueue.size() << "\n";
    }
};

int main() {
    StudentRecordSystem sys;

    // Sample initial records
    sys.insertStudent(101, "Rohan", 88.5, "Computer Science");
    sys.insertStudent(102, "Aisha", 92.0, "IT");
    sys.insertStudent(103, "Vikram", 76.5, "Electronics");

    int choice, rollNo;
    float marks;
    string name, course, query;

    while (true) {
        cout << "\n=== Student Record & Support System ===\n";
        cout << "1. Insert Student\n";
        cout << "2. Delete Student\n";
        cout << "3. Search Student (by Roll No)\n";
        cout << "4. Display All Students\n";
        cout << "5. Sort by Marks\n";
        cout << "6. Sort by Name\n";
        cout << "7. Raise Support Ticket\n";
        cout << "8. Resolve Next Support Ticket\n";
        cout << "9. View Pending Ticket Count\n";
        cout << "10. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore(); // Clear newline from buffer

        switch (choice) {
            case 1:
                cout << "Enter Roll No: ";
                cin >> rollNo;
                cin.ignore();
                cout << "Enter Name: ";
                getline(cin, name);
                cout << "Enter Marks: ";
                cin >> marks;
                cin.ignore();
                cout << "Enter Course: ";
                getline(cin, course);
                sys.insertStudent(rollNo, name, marks, course);
                break;

            case 2:
                cout << "Enter Roll No to delete: ";
                cin >> rollNo;
                sys.deleteStudent(rollNo);
                break;

            case 3:
                cout << "Enter Roll No to search: ";
                cin >> rollNo;
                sys.searchStudent(rollNo);
                break;

            case 4:
                sys.displayAll();
                break;

            case 5:
                sys.sortByMarks();
                break;

            case 6:
                sys.sortByName();
                break;

            case 7:
                cout << "Enter Roll No: ";
                cin >> rollNo;
                cin.ignore();
                cout << "Enter Query: ";
                getline(cin, query);
                sys.raiseTicket(rollNo, query);
                break;

            case 8:
                sys.resolveTicket();
                break;

            case 9:
                sys.viewTicketCount();
                break;

            case 10:
                cout << "Exiting...\n";
                return 0;

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }
}