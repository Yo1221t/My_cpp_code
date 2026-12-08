#include <iostream>
#include <string>
#include <limits>
using namespace std;

// Node structure
struct Node {
    int id;
    string name;
    string department;
    int year;

    Node* next;
    Node* prev;
};

// Head and Tail pointers
Node* head = NULL;
Node* tail = NULL;

// Check duplicate ID
bool isDuplicate(int id) {
    Node* temp = head;

    while (temp != NULL) {
        if (temp->id == id)
            return true;

        temp = temp->next;
    }

    return false;
}

// Create new node
Node* createNode(int id, string name,
                 string department, int year) {

    Node* newNode = new Node;

    newNode->id = id;
    newNode->name = name;
    newNode->department = department;
    newNode->year = year;

    newNode->next = NULL;
    newNode->prev = NULL;

    return newNode;
}

// Add student at beginning
void addBeginning(int id, string name,
                  string department, int year) {

    if (isDuplicate(id)) {
        cout << "Duplicate ID is not allowed!\n";
        return;
    }

    Node* newNode = createNode(id, name, department, year);

    if (head == NULL) {
        head = tail = newNode;
    }
    else {
        newNode->next = head;
        head->prev = newNode;
        head = newNode;
    }

    cout << "Student added successfully!\n";
}

// Add student at end
void addEnd(int id, string name,
            string department, int year) {

    if (isDuplicate(id)) {
        cout << "Duplicate ID is not allowed!\n";
        return;
    }

    Node* newNode = createNode(id, name, department, year);

    if (head == NULL) {
        head = tail = newNode;
    }
    else {
        tail->next = newNode;
        newNode->prev = tail;
        tail = newNode;
    }

    cout << "Student added successfully!\n";
}

// Insert at specified position
void insertPosition(int id, string name,
                    string department, int year, int pos) {

    if (isDuplicate(id)) {
        cout << "Duplicate ID is not allowed!\n";
        return;
    }

    if (pos <= 1) {
        addBeginning(id, name, department, year);
        return;
    }

    Node* temp = head;
    int count = 1;

    while (temp != NULL && count < pos - 1) {
        temp = temp->next;
        count++;
    }

    if (temp == NULL) {
        cout << "Invalid position!\n";
        return;
    }

    if (temp == tail) {
        addEnd(id, name, department, year);
        return;
    }

    Node* newNode = createNode(id, name, department, year);

    newNode->next = temp->next;
    newNode->prev = temp;

    temp->next->prev = newNode;
    temp->next = newNode;

    cout << "Student inserted successfully!\n";
}

// Display from head to tail
void displayForward() {

    Node* temp = head;

    if (head == NULL) {
        cout << "List is empty!\n";
        return;
    }

    cout << "\nStudent Records (Forward):\n";

    while (temp != NULL) {
        cout << "ID: " << temp->id
             << " Name: " << temp->name
             << " Department: " << temp->department
             << " Year: " << temp->year << endl;

        temp = temp->next;
    }
}

// Display from tail to head
void displayBackward() {

    Node* temp = tail;

    if (tail == NULL) {
        cout << "List is empty!\n";
        return;
    }

    cout << "\nStudent Records (Backward):\n";

    while (temp != NULL) {
        cout << "ID: " << temp->id
             << " Name: " << temp->name
             << " Department: " << temp->department
             << " Year: " << temp->year << endl;

        temp = temp->prev;
    }
}

// Search student by ID
void searchStudent(int id) {

    Node* temp = head;

    while (temp != NULL) {

        if (temp->id == id) {
            cout << "Student Found!\n";
            cout << "ID: " << temp->id << endl;
            cout << "Name: " << temp->name << endl;
            cout << "Department: " << temp->department << endl;
            cout << "Year: " << temp->year << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Student not found!\n";
}

// Update student information
void updateStudent(int id) {

    Node* temp = head;

    while (temp != NULL) {

        if (temp->id == id) {

            cout << "Enter new name: ";
            getline(cin, temp->name);

            cout << "Enter new department: ";
            getline(cin, temp->department);

            cout << "Enter new year: ";
            cin >> temp->year;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Student updated successfully!\n";
            return;
        }

        temp = temp->next;
    }

    cout << "Student not found!\n";
}

// Delete student by ID
void deleteStudent(int id) {

    Node* temp = head;

    while (temp != NULL) {

        if (temp->id == id) {

            if (temp == head && temp == tail) {
                head = tail = NULL;
            }
            else if (temp == head) {
                head = head->next;
                head->prev = NULL;
            }
            else if (temp == tail) {
                tail = tail->prev;
                tail->next = NULL;
            }
            else {
                temp->prev->next = temp->next;
                temp->next->prev = temp->prev;
            }

            delete temp;

            cout << "Student deleted successfully!\n";
            return;
        }

        temp = temp->next;
    }

    cout << "Student not found!\n";
}

// Count total students
int countStudents() {

    int count = 0;
    Node* temp = head;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    return count;
}

// Main function
int main() {

    int choice, id, year, pos;
    string name, department;

    do {

        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student at Beginning\n";
        cout << "2. Add Student at End\n";
        cout << "3. Insert at Position\n";
        cout << "4. Display Forward\n";
        cout << "5. Display Backward\n";
        cout << "6. Search Student\n";
        cout << "7. Update Student\n";
        cout << "8. Delete Student\n";
        cout << "9. Count Students\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {

        case 1:
        case 2:
        case 3:

            cout << "Enter Student ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter Student Name: ";
            getline(cin, name);

            cout << "Enter Department: ";
            getline(cin, department);

            cout << "Enter Year: ";
            cin >> year;

            if (choice == 3) {
                cout << "Enter Position: ";
                cin >> pos;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 1)
                addBeginning(id, name, department, year);

            else if (choice == 2)
                addEnd(id, name, department, year);

            else
                insertPosition(id, name, department, year, pos);

            break;

        case 4:
            displayForward();
            break;

        case 5:
            displayBackward();
            break;

        case 6:
            cout << "Enter Student ID: ";
            cin >> id;
            searchStudent(id);
            break;

        case 7:
            cout << "Enter Student ID: ";
            cin >> id;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            updateStudent(id);
            break;

        case 8:
            cout << "Enter Student ID: ";
            cin >> id;
            deleteStudent(id);
            break;

        case 9:
            cout << "Total Students: " << countStudents() << endl;
            break;

        case 0:
            cout << "Thank you for using the system!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    // Free allocated memory
    while (head != NULL) {
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    tail = NULL;

    return 0;
}
