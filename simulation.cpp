#include <iostream>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int value) {
        data = value;
        next = NULL;
    }
};

class CircularLinkedList {
private:
    Node* last;   // Points to the last node

public:
    CircularLinkedList() {
        last = NULL;
    }

    // Insert at the end
    void insertEnd(int value) {
        Node* newNode = new Node(value);

        if (last == NULL) {
            last = newNode;
            last->next = last;
        } else {
            newNode->next = last->next;
            last->next = newNode;
            last = newNode;
        }
        cout << value << " inserted at end." << endl;
    }

    // Insert at the beginning
    void insertBegin(int value) {
        Node* newNode = new Node(value);

        if (last == NULL) {
            last = newNode;
            last->next = last;
        } else {
            newNode->next = last->next;
            last->next = newNode;
        }
        cout << value << " inserted at beginning." << endl;
    }

    // Delete a given value
    void deleteValue(int value) {
        if (last == NULL) {
            cout << "List is empty. Cannot delete." << endl;
            return;
        }

        Node* curr = last->next;
        Node* prev = last;

        // Searching for the node
        do {
            if (curr->data == value)
                break;
            prev = curr;
            curr = curr->next;
        } while (curr != last->next);

        // If value not found
        if (curr->data != value) {
            cout << "Value not found in list." << endl;
            return;
        }

        // Single node case
        if (curr == last && curr == last->next) {
            last = NULL;
        }
        // Deleting last node
        else if (curr == last) {
            prev->next = curr->next;
            last = prev;
        }
        // Deleting any other node
        else {
            prev->next = curr->next;
        }

        delete curr;
        cout << value << " deleted from the list." << endl;
    }

    // Display list
    void display() {
        if (last == NULL) {
            cout << "List is empty." << endl;
            return;
        }

        Node* temp = last->next;
        cout << "Circular Linked List: ";

        do {
            cout << temp->data << " ";
            temp = temp->next;
        } while (temp != last->next);

        cout << endl;
    }
};

int main() {
    CircularLinkedList cll;
    int choice, value;

    while (true) {
        cout << "\n---- CIRCULAR LINKED LIST ----\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Delete a Value\n";
        cout << "4. Display\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            cll.insertBegin(value);
            break;

        case 2:
            cout << "Enter value to insert: ";
            cin >> value;
            cll.insertEnd(value);
            break;

        case 3:
            cout << "Enter value to delete: ";
            cin >> value;
            cll.deleteValue(value);
            break;

        case 4:
            cll.display();
            break;

        case 5:
            cout << "Exiting..." << endl;
            return 0;

        default:
            cout << "Invalid choice! Try again." << endl;
        }
    }
}
