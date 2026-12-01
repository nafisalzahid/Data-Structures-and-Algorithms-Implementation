#include <bits/stdc++.h>
using namespace std;

class Node {
public:
    int data;
    Node* next;

    Node(int data) {
        this->data = data;
        this->next = NULL;
    }
};

class CircularLinkedList {
private:
    Node* head;

    Node* Get_Last_Node() const {
        if (head == NULL) {
            return NULL;
        }
        Node* last_node = head;
        while (last_node->next != head) {
            last_node = last_node->next;
        }
        return last_node;
    }

    Node* Recursive_Reverse_Helper(Node* cur, Node* tail) {
        if (cur->next == tail) {
            return tail;
        }
        Node* newHead = Recursive_Reverse_Helper(cur->next, tail);
        cur->next->next = cur;
        cur->next = tail;
        return newHead;
    }

public:
    CircularLinkedList() {
        head = NULL;
    }

    ~CircularLinkedList() {
        Free_List();
    }

    int Get_Length() const {
        if (head == NULL) {
            return 0;
        }
        int count = 0;
        Node* temp = head;
        do {
            count++;
            temp = temp->next;
        } while (temp != head);
        return count;
    }

    int Search_Value(int val) const {
        if (head == NULL) {
            return -1;
        }
        int index = 0;
        Node* temp = head;
        do {
            if (temp->data == val) {
                return index;
            }
            index++;
            temp = temp->next;
        } while (temp != head);
        return -1;
    }

    void Insert_At_End(int val) {
        Node* v = new Node(val);
        if (head == NULL) {
            head = v;
            v->next = head;
            return;
        }
        Node* last_node = Get_Last_Node();
        last_node->next = v;
        v->next = head;
    }

    void Insert_At_Beginning(int val) {
        Node* v = new Node(val);
        if (head == NULL) {
            head = v;
            v->next = head;
            return;
        }
        Node* last_node = Get_Last_Node();
        last_node->next = v;
        v->next = head;
        head = v;
    }

    void Insert_At_Position(int val, int pos) {
        if (head == NULL || pos <= 0) {
            Insert_At_Beginning(val);
            return;
        }
        Node* v = new Node(val);
        Node* temp = head;
        for (int i = 0; i < pos - 1 && temp->next != head; i++) {
            temp = temp->next;
        }
        v->next = temp->next;
        temp->next = v;
    }

    void Delete_At_Head() {
        if (head == NULL) {
            return;
        }
        if (head->next == head) {
            delete head;
            head = NULL;
            return;
        }
        Node* temp = head;
        Node* last_node = Get_Last_Node();
        last_node->next = head->next;
        head = last_node->next;
        delete temp;
    }

    void Delete_At_End() {
        if (head == NULL) {
            return;
        }
        if (head->next == head) {
            delete head;
            head = NULL;
            return;
        }
        Node* last_node = Get_Last_Node();
        Node* temp = head;
        while (temp->next != last_node) {
            temp = temp->next;
        }
        temp->next = last_node->next;
        delete last_node;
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
        for (int i = 0; i < pos - 1 && temp->next != head; i++) {
            temp = temp->next;
        }
        if (temp->next == head) {
            return;
        }
        Node* del = temp->next;
        temp->next = temp->next->next;
        delete del;
        del = NULL;
    }

    void Print_List() const {
        Node* temp = head;
        if (temp == NULL) {
            return;
        }
        if (temp->next == temp) {
            cout << temp->data << endl;
            return;
        }
        while (temp->next != head) {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << temp->data << endl;
    }

    void Reverse_List() {
        if (head == NULL || head->next == head) {
            return;
        }
        Node* prev = head;
        Node* cur = head->next;
        Node* nxt = NULL;
        while (cur != head) {
            nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        head->next = prev;
        head = prev;
    }

    void Reverse_List_Recursive() {
        if (head == NULL || head->next == head) {
            return;
        }
        Node* tail = Get_Last_Node();
        head = Recursive_Reverse_Helper(head, tail);
    }

    void Free_List() {
        while (head != NULL) {
            Delete_At_Head();
        }
    }
};

int main() {
    CircularLinkedList list;

    // 1. Edge cases on an empty list
    cout << "Empty length: " << list.Get_Length() << ", Search 10: " << list.Search_Value(10) << endl;
    list.Print_List();
    list.Delete_At_Head();
    list.Delete_At_End();
    list.Delete_At_Position(0);
    list.Reverse_List();
    list.Reverse_List_Recursive();
    cout << endl;

    // 2. Single-node list and single-node deletions
    list.Insert_At_End(10);
    cout << "Single node: ";
    list.Print_List();
    cout << "Length: " << list.Get_Length() << ", Search 10: " << list.Search_Value(10) << endl;
    cout << endl;

    list.Delete_At_Head();
    cout << "After deleting single head (expect empty): ";
    list.Print_List();
    cout << "Length after delete: " << list.Get_Length() << endl;
    cout << endl;

    // 3. Insertions at beginning, end, and 0-based positions
    list.Insert_At_Beginning(20);    // 20
    list.Insert_At_End(40);          // 20 -> 40
    list.Insert_At_Position(10, 0);  // 10 -> 20 -> 40
    list.Insert_At_Position(30, 2);  // 10 -> 20 -> 30 -> 40
    list.Insert_At_Position(50, 99); // clamps to end: 10 -> 20 -> 30 -> 40 -> 50
    cout << "After insertions: ";
    list.Print_List();
    cout << "Length: " << list.Get_Length() << endl;
    cout << "Search 30: " << list.Search_Value(30) << ", Search 999: " << list.Search_Value(999) << endl;
    cout << endl;

    // 4. Deletions at head, end, position, and out-of-bounds index
    list.Delete_At_Head();          // 20 -> 30 -> 40 -> 50
    list.Delete_At_End();           // 20 -> 30 -> 40
    list.Delete_At_Position(1);    // 20 -> 40
    list.Delete_At_Position(10);   // out-of-bounds: no change (20 -> 40)
    cout << "After deletions: ";
    list.Print_List();
    cout << "Length: " << list.Get_Length() << ", Search 30: " << list.Search_Value(30) << endl;
    cout << endl;

    // 5. Iterative and recursive reversals
    list.Insert_At_End(60);       // 20 -> 40 -> 60
    list.Reverse_List();            // 60 -> 40 -> 20
    cout << "After iterative reverse: ";
    list.Print_List();
    cout << "Search 60: " << list.Search_Value(60) << endl;
    cout << endl;

    list.Reverse_List_Recursive();  // 20 -> 40 -> 60
    cout << "After recursive reverse: ";
    list.Print_List();
    cout << "Search 60: " << list.Search_Value(60) << ", Length: " << list.Get_Length() << endl;
    cout << endl;

    // 6. Clean up remaining nodes
    list.Free_List();
    return 0;
}
