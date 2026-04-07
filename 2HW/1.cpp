#include <iostream>
using namespace std;

struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = NULL;
    }
};

class LinkedList {
public:
    Node* head;

    LinkedList() {
        head = NULL;
    }

    void addFirst(int val) {
        Node* newNode = new Node(val);
        newNode->next = head;
        head = newNode;
    }

    void addLast(int val) {
        Node* newNode = new Node(val);

        if (head == NULL) {
            head = newNode;
            return;
        }

        Node* cur = head;
        while (cur->next != NULL) {
            cur = cur->next;
        }

        cur->next = newNode;
    }

    void removeLast() {
        if (head == NULL) return;

        if (head->next == NULL) {
            delete head;
            head = NULL;
            return;
        }

        Node* cur = head;
        while (cur->next->next != NULL) {
            cur = cur->next;
        }

        delete cur->next;
        cur->next = NULL;
    }

    void printList() {
        Node* cur = head;

        while (cur != NULL) {
            cout << cur->data << " -> ";
            cur = cur->next;
        }
        cout << "null\n";
    }

    bool search(int val) {
        Node* cur = head;

        while (cur != NULL) {
            if (cur->data == val) return true;
            cur = cur->next;
        }

        return false;
    }

    void insertAt(int index, int val) {
        if (index == 0) {
            addFirst(val);
            return;
        }

        Node* newNode = new Node(val);
        Node* cur = head;

        for (int i = 0; i < index - 1; i++) {
            if (cur == NULL) return;
            cur = cur->next;
        }

        newNode->next = cur->next;
        cur->next = newNode;
    }

    void removeByValue(int val) {
        if (head == NULL) return;

        if (head->data == val) {
            Node* temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node* cur = head;

        while (cur->next != NULL && cur->next->data != val) {
            cur = cur->next;
        }

        if (cur->next != NULL) {
            Node* temp = cur->next;
            cur->next = cur->next->next;
            delete temp;
        }
    }

    void merge(LinkedList& other) {
        if (head == NULL) {
            head = other.head;
            return;
        }

        Node* cur = head;
        while (cur->next != NULL) {
            cur = cur->next;
        }

        cur->next = other.head;
    }

    void reverse() {
        Node* prev = NULL;
        Node* cur = head;
        Node* next = NULL;

        while (cur != NULL) {
            next = cur->next;
            cur->next = prev;
            prev = cur;
            cur = next;
        }

        head = prev;
    }

    void sort() {
        Node* sorted = NULL;
        Node* cur = head;

        while (cur != NULL) {
            Node* next = cur->next;

            if (sorted == NULL || sorted->data >= cur->data) {
                cur->next = sorted;
                sorted = cur;
            } else {
                Node* temp = sorted;
                while (temp->next != NULL && temp->next->data < cur->data) {
                    temp = temp->next;
                }

                cur->next = temp->next;
                temp->next = cur;
            }

            cur = next;
        }

        head = sorted;
    }
};

int main() {
    LinkedList list;

    list.addFirst(3);
    list.addFirst(1);
    list.addLast(5);
    list.addLast(2);

    cout << "Original: ";
    list.printList();

    cout << "Search 5: " << list.search(5) << endl;

    list.insertAt(2, 10);
    cout << "After insert: ";
    list.printList();

    list.removeByValue(10);
    cout << "After remove 10: ";
    list.printList();

    list.removeLast();
    cout << "After remove last: ";
    list.printList();

    list.reverse();
    cout << "Reversed: ";
    list.printList();

    list.sort();
    cout << "Sorted: ";
    list.printList();

    return 0;
}