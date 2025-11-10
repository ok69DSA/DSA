#include <iostream>
using namespace std;
class node {
public:
    int id;
    string name;
    string course;
    node* next;
    node(int i, string n, string c) {
        id = i;
        name = n;
        course = c;
        next = NULL;
    }
};
class list {
public:
    node* head;
    node* tail;
    list() {
        head = tail = NULL;
    }
	void insert_head(int id, string name, string course) {
        node* newnode = new node(id, name, course);
        if (head == NULL) {
            head = tail = newnode;
            return;
        }
        newnode->next = head;
        head = newnode;
        cout << "\nInserted at beginning.\n";
    }
    void insert_tail(int id, string name, string course) {
        node* newnode = new node(id, name, course);
        if (head == NULL) {
            head = tail = newnode;
            return;
        }
        tail->next = newnode;
        tail = newnode;
        cout << "\nInserted at end.\n";
    }
    void insert_at(int id, string name, string course, int key) {
        if (head == NULL) {
            cout << "\nList is empty. Cannot insert.\n";
            return;
        }
        node* temp = head;
        while (temp != NULL && temp->id != key) {
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "\nStudent ID " << key << " not found.\n";
            return;
        }
        node* newnode = new node(id, name, course);
        newnode->next = temp->next;
        temp->next = newnode;
        if (temp == tail)
            tail = newnode;
        cout << "\nInserted after ID " << key << ".\n";
    }
    void deletestudent(int key) {
        if (head == NULL) {
            cout << "\n List is empty.\n";
            return;
        }
        node* temp = head;
        node* prev = NULL;
        if (temp != NULL && temp->id == key) {
            head = temp->next;
            delete temp;
            if (head == NULL)
                tail = NULL;
            cout << "\n Student deleted successfully.\n";
            return;
        }
        while (temp != NULL && temp->id != key) {
            prev = temp;
            temp = temp->next;
        }
        if (temp == NULL) {
            cout << "\nStudent ID not found.\n";
            return;
        }
        prev->next = temp->next;
        if (temp == tail)
            tail = prev;
        delete temp;
        cout << "\n Student deleted successfully.\n";
    }
    void search(int key) {
        if (head == NULL) {
            cout << "\nList is empty.\n";
            return;
        }
        node* temp = head;
        while (temp != NULL) {
            if (temp->id == key) {
                cout << "\nStudent Found:\n";
                cout << "ID: " << temp->id << endl;
                cout << "Name: " << temp->name << endl;
                cout << "Course: " << temp->course << endl;
                return;
            }
            temp = temp->next;
        }
        cout << "\n not found.\n";
    }
    void display() {
        if (head == NULL) {
            cout << "\nNot found.\n";
            return;
        }
        node* temp = head;
        while (temp != NULL) {
            cout << "ID: " << temp->id
                 << " | Name: " << temp->name
                 << " | Course: " << temp->course << endl;
            temp = temp->next;
        }
    }
};
int main() {
    list l;
    int choice;

    do {
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert After Specific ID\n";
        cout << "4. Delete Student\n";
        cout << "5. Search Student\n";
        cout << "6. Display All Students\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        int id, key;
        string name, course;

        switch (choice) {
        case 1:
            cout << "Enter ID, Name, and Course: ";
            cin >> id >> name >> course;
            l.insert_head(id, name, course);
            break;

        case 2:
            cout << "Enter ID, Name, and Course: ";
            cin >> id >> name >> course;
            l.insert_tail(id, name, course);
            break;

        case 3:
            cout << "Enter ID, Name, Course and Key (Insert After ID): ";
            cin >> id >> name >> course >> key;
            l.insert_at(id, name, course, key);
            break;

        case 4:
            cout << "Enter ID to delete: ";
            cin >> key;
            l.deletestudent(key);
            break;

        case 5:
            cout << "Enter ID to search: ";
            cin >> key;
            l.search(key);
            break;

        case 6:
            l.display();
            break;

        case 0:
            cout << "\nExiting program...\n";
            break;

        default:
            cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}

