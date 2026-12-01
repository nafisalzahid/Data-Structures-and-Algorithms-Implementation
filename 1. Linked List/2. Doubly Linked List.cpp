#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node* prev;

    Node(int data) {
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

class DoublyLinkedList {
private:
    Node* head;
    Node* tail;

    Node* Reverse_Recursive_Helper(Node* cur) {
        if (cur == NULL) {
            tail = NULL;
            return NULL;
        }
        if (cur->next == NULL) {
            cur->prev = NULL;
            tail = cur;
            return cur;
        }
        Node* nextNode = cur->next;
        Node* newHead = Reverse_Recursive_Helper(nextNode);
        nextNode->next = cur;
        cur->prev = nextNode;
        cur->next = NULL;
        if (newHead != NULL && newHead != cur) {
            tail = cur;
        }
        newHead->prev = NULL;
        return newHead;
    }

public:
    DoublyLinkedList() {
        head = NULL;
        tail = NULL;
    }

    ~DoublyLinkedList() {
        Free_List();
    }

    int Get_Length() const {
        int count = 0;
        Node* temp = head;
        while (temp != NULL) {
            count++;
            temp = temp->next;
        }
        return count;
    }

    int Search_Value(int val) const {
        int index = 0;
        Node* temp = head;
        while (temp != NULL) {
            if (temp->data == val) {
                return index;
            }
            index++;
            temp = temp->next;
        }
        return -1;
    }

    void Insert_At_Head(int val) {
        Node* v = new Node(val);
        v->next = head;
        if (head != NULL) {
            head->prev = v;
        } else {
            tail = v;
        }
        head = v;
    }

    void Insert_At_Position(int val, int pos) {
        if (head == NULL || pos <= 0) {
            Insert_At_Head(val);
            return;
        }
        Node* v = new Node(val);
        Node* temp = head;
        for (int i = 0; i < pos - 1 && temp->next != NULL; i++) {
            temp = temp->next;
        }
        v->next = temp->next;
        v->prev = temp;
        if (temp->next != NULL) {
            temp->next->prev = v;
        } else {
            tail = v;
        }
        temp->next = v;
    }

    void Insert_At_Tail(int val) {
        Node* v = new Node(val);
        if (head == NULL) {
            head = v;
            tail = v;
            return;
        }
        tail->next = v;
        v->prev = tail;
        tail = v;
    }

    void Delete_At_Head() {
        if (head == NULL) {
            return;
        }
        Node* temp = head;
        head = head->next;
        if (head != NULL) {
            head->prev = NULL;
        } else {
            tail = NULL;
        }
        delete temp;
    }

    void Delete_At_Tail() {
        if (head == NULL) {
            return;
        }
        if (head->next == NULL) {
            delete head;
            head = NULL;
            tail = NULL;
            return;
        }
        Node* temp = tail;
        tail = tail->prev;
        if (tail != NULL) {
            tail->next = NULL;
        }
        delete temp;
    }

    void Delete_At_Position(int pos) {
        if (head == NULL || pos < 0) {
            return;
        }
        if (pos == 0) {
            Delete_At_Head();
            return;
        }
        Node* temp = head;
        for (int i = 0; i < pos - 1 && temp->next != NULL; i++) {
            temp = temp->next;
        }
        if (temp->next == NULL) {
            return;
        }
        Node* del = temp->next;
        temp->next = del->next;
        if (del->next != NULL) {
            del->next->prev = temp;
        } else {
            tail = temp;
        }
        delete del;
    }

    void Print_List() const {
        Node* temp = head;
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    void Reverse_Print() const {
        Node* temp = tail;
        while (temp != NULL) {
            cout << temp->data << " ";
            temp = temp->prev;
        }
        cout << endl;
    }

    void Reverse_List() {
        if (head == NULL) {
            return;
        }
        Node* oldHead = head;
        Node* prv = NULL;
        Node* cur = head;
        Node* nxt = NULL;
        while (cur != NULL) {
            nxt = cur->next;
            cur->next = prv;
            cur->prev = nxt;
            prv = cur;
            cur = nxt;
        }
        head = prv;
        tail = oldHead;
    }

    void Reverse_List_Recursive() {
        head = Reverse_Recursive_Helper(head);
    }

    void Free_List() {
        while (head != NULL) {
            Delete_At_Head();
        }
        tail = NULL;
    }
};

int main() {
    DoublyLinkedList list;

    // 1. Empty list edge cases
    cout << "--- Empty list ---\n";
    cout << "Length: " << list.Get_Length() << endl;
    cout << "Search 10: " << list.Search_Value(10) << endl;
    list.Print_List();
    list.Reverse_Print();
    list.Delete_At_Head();
    list.Delete_At_Tail();
    list.Delete_At_Position(0);
    list.Reverse_List();
    list.Reverse_List_Recursive();
    list.Free_List();
    cout << endl;

    // 2. Single-node insert and delete (head & tail)
    cout << "--- Single node ---\n";
    list.Insert_At_Head(10);
    list.Print_List();
    list.Reverse_Print();
    cout << "Length: " << list.Get_Length() << ", Search 10: " << list.Search_Value(10) << endl;
    list.Delete_At_Tail();
    list.Print_List();
    cout << "Length after delete: " << list.Get_Length() << endl;

    list.Insert_At_Tail(20);
    list.Delete_At_Head();
    list.Print_List();
    cout << endl;

    // 3. Insertions at head, tail, and specific positions
    cout << "--- Insertions ---\n";
    list.Insert_At_Position(100, -1); // Clamps to head (pos <= 0): 100
    list.Insert_At_Head(5);           // 5, 100
    list.Insert_At_Tail(30);          // 5, 100, 30
    list.Insert_At_Position(15, 1);   // 5, 15, 100, 30
    list.Insert_At_Position(99, 50);  // Clamps to tail (pos >= length): 5, 15, 100, 30, 99
    list.Print_List();
    list.Reverse_Print();
    cout << "Length: " << list.Get_Length() << endl;
    cout << "Search 100: " << list.Search_Value(100) << ", Search 999: " << list.Search_Value(999) << endl;
    cout << endl;

    // 4. Deletions at head, tail, middle, and out-of-range positions
    cout << "--- Deletions ---\n";
    list.Delete_At_Position(-2);      // Invalid negative pos -> no-op
    list.Delete_At_Position(50);      // Out of range -> no-op
    list.Delete_At_Head();            // Removes 5 -> 15, 100, 30, 99
    list.Delete_At_Tail();            // Removes 99 -> 15, 100, 30
    list.Delete_At_Position(1);       // Removes 100 -> 15, 30
    list.Print_List();
    list.Reverse_Print();
    cout << "Length: " << list.Get_Length() << ", Search 100: " << list.Search_Value(100) << endl;
    cout << endl;

    // 5. Iterative reversal
    cout << "--- Iterative reverse ---\n";
    list.Insert_At_Tail(45);
    list.Insert_At_Tail(60);          // 15, 30, 45, 60
    list.Reverse_List();              // 60, 45, 30, 15
    list.Print_List();
    list.Reverse_Print();
    cout << "Search 30 after reverse: " << list.Search_Value(30) << endl;
    cout << endl;

    // 6. Recursive reversal (multi-node and single-node)
    cout << "--- Recursive reverse ---\n";
    list.Reverse_List_Recursive();    // 15, 30, 45, 60
    list.Print_List();
    list.Reverse_Print();
    cout << endl;

    DoublyLinkedList singleList;
    singleList.Insert_At_Head(77);
    singleList.Reverse_List_Recursive();
    singleList.Print_List();
    singleList.Reverse_Print();
    singleList.Free_List();
    cout << endl;

    // 7. Free remaining list
    cout << "--- Free list ---\n";
    list.Free_List();
    list.Print_List();
    list.Reverse_Print();
    cout << "Length after free: " << list.Get_Length() << endl;

    return 0;
}
