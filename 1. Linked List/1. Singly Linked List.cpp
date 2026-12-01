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

class SinglyLinkedList {
private:
    Node* head;

    Node* Reverse_Recursive_Helper(Node* cur) {
        if (cur == NULL || cur->next == NULL) {
            return cur;
        }
        Node* newHead = Reverse_Recursive_Helper(cur->next);
        cur->next->next = cur;
        cur->next = NULL;
        return newHead;
    }

public:
    SinglyLinkedList() {
        head = NULL;
    }

    ~SinglyLinkedList() {
        Free_List();
    }

    Node* Get_Head() const {
        return head;
    }

    void Set_Head(Node* newHead) {
        head = newHead;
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
        head = v;
    }

    void Insert_At_Position(int val, int pos) {
        if (head == NULL || pos <= 1) {
            Insert_At_Head(val);
            return;
        }
        Node* v = new Node(val);
        Node* temp = head;
        for (int i = 0; i < pos - 1 && temp->next != NULL; i++) {
            temp = temp->next;
        }
        v->next = temp->next;
        temp->next = v;
    }

    void Insert_At_Tail(int val) {
        if (head == NULL) {
            Insert_At_Head(val);
            return;
        }
        Node* v = new Node(val);
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = v;
        v->next = NULL;
    }

    void Delete_At_Head() {
        if (head == NULL) {
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
    }

    void Delete_At_Tail() {
        if (head == NULL) {
            return;
        }
        if (head->next == NULL) {
            delete head;
            head = NULL;
            return;
        }
        Node* temp = head;
        while (temp->next->next != NULL) {
            temp = temp->next;
        }
        Node* del = temp->next;
        temp->next = NULL;
        delete del;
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
        temp->next = temp->next->next;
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

    void Reverse_List() {
        if (head == NULL) {
            return;
        }
        Node* prev = NULL;
        Node* cur = head;
        Node* nxt = NULL;
        while (cur != NULL) {
            nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        head = prev;
    }

    void Reverse_List_Recursive() {
        head = Reverse_Recursive_Helper(head);
    }

    void Floyd_Cycle_Finding() const {
        Node* slowptr = head;
        Node* fastptr = head;
        while (fastptr != NULL && fastptr->next != NULL) {
            slowptr = slowptr->next;
            fastptr = fastptr->next->next;
            if (slowptr == fastptr) {
                cout << "Cycle Found" << endl;
                return;
            }
        }
        cout << "No Cycle Found" << endl;
    }

    Node* Cycle_Starting_Node() const {
        Node* slowptr = head;
        Node* fastptr = head;
        bool cycle = false;
        while (fastptr != NULL && fastptr->next != NULL) {
            slowptr = slowptr->next;
            fastptr = fastptr->next->next;
            if (slowptr == fastptr) {
                cycle = true;
                break;
            }
        }
        if (!cycle) {
            return NULL;
        }
        slowptr = head;
        while (fastptr != slowptr) {
            fastptr = fastptr->next;
            slowptr = slowptr->next;
        }
        return slowptr;
    }

    int Cycle_Length() const {
        Node* starting_node = Cycle_Starting_Node();
        if (starting_node == NULL) {
            return 0;
        }
        Node* temp = starting_node->next;
        int length = 1;
        while (temp != NULL && temp != starting_node) {
            temp = temp->next;
            length++;
        }
        return length;
    }

    void Free_List() {
        while (head != NULL) {
            Delete_At_Head();
        }
    }
};

void Print_Cycle_Info(const string& label, const SinglyLinkedList& list) {
    cout << "--- " << label << " ---" << endl;
    list.Floyd_Cycle_Finding();
    Node* start = list.Cycle_Starting_Node();
    cout << "Cycle start: " << (start ? to_string(start->data) : "NULL") << endl;
    cout << "Cycle length: " << list.Cycle_Length() << endl;
}

int main() {
    SinglyLinkedList list;

    // 1. Empty list edge cases
    cout << "=== 1. Empty List ===" << endl;
    cout << "Length: " << list.Get_Length() << endl;
    cout << "Search 10: " << list.Search_Value(10) << endl;
    list.Delete_At_Head();
    list.Delete_At_Tail();
    list.Delete_At_Position(0);
    list.Delete_At_Position(3);
    list.Reverse_List();
    list.Reverse_List_Recursive();
    list.Print_List();
    Print_Cycle_Info("Empty cycle check", list);

    // 2. Single-node edge cases (insert, reverse, delete)
    cout << "\n=== 2. Single Node ===" << endl;
    list.Insert_At_Position(10, 5); // Empty list inserts at head
    list.Print_List();              // 10
    cout << "Length: " << list.Get_Length() << ", Search 10: " << list.Search_Value(10) << endl;
    list.Reverse_List();
    list.Print_List();              // 10
    list.Reverse_List_Recursive();
    list.Print_List();              // 10
    list.Delete_At_Tail();
    list.Print_List();              // (empty)
    cout << "Length after delete: " << list.Get_Length() << endl;

    list.Insert_At_Tail(20);
    list.Delete_At_Head();
    list.Print_List();              // (empty)

    // 3. Insertions (head, tail, valid pos, negative/0 pos, out-of-bounds pos)
    cout << "\n=== 3. Insertions ===" << endl;
    list.Insert_At_Head(20);        // 20
    list.Insert_At_Head(10);        // 10 -> 20
    list.Insert_At_Tail(40);        // 10 -> 20 -> 40
    list.Insert_At_Position(30, 2); // 10 -> 20 -> 30 -> 40
    list.Insert_At_Position(5, -1); // pos <= 1 inserts at head: 5 -> 10 -> 20 -> 30 -> 40
    list.Insert_At_Position(50, 99);// Large pos appends at tail: 5 -> 10 -> 20 -> 30 -> 40 -> 50
    list.Print_List();
    cout << "Length: " << list.Get_Length() << endl;
    cout << "Search 30: " << list.Search_Value(30) << ", Search 100: " << list.Search_Value(100) << endl;

    // 4. Iterative and recursive reversal
    cout << "\n=== 4. Reversals ===" << endl;
    list.Reverse_List();
    list.Print_List();              // 50 40 30 20 10 5
    cout << "Search 30 after reverse: " << list.Search_Value(30) << endl;
    list.Reverse_List_Recursive();
    list.Print_List();              // 5 10 20 30 40 50

    // 5. Deletions (head, middle pos, tail, negative/out-of-bounds pos)
    cout << "\n=== 5. Deletions ===" << endl;
    list.Delete_At_Head();          // Removes 5 -> 10 20 30 40 50
    list.Delete_At_Position(2);   // Removes index 2 (30) -> 10 20 40 50
    list.Delete_At_Position(-2);  // Invalid negative pos -> no change
    list.Delete_At_Position(99);  // Out-of-range pos -> no change
    Delete_At_Tail_Unused:
    list.Delete_At_Tail();          // Removes 50 -> 10 20 40
    list.Print_List();
    cout << "Length: " << list.Get_Length() << ", Search 30: " << list.Search_Value(30) << endl;
    Print_Cycle_Info("Acyclic list", list);

    list.Free_List();

    // 6. Cycle cases: single-node self-loop, cycle at head, cycle in middle
    cout << "\n=== 6. Cycle Cases ===" << endl;
    SinglyLinkedList selfLoopList;
    Node* selfLoop = new Node(1);
    selfLoop->next = selfLoop;
    selfLoopList.Set_Head(selfLoop);
    Print_Cycle_Info("Self-loop (1 -> 1)", selfLoopList);
    // Break cycle before destructor/Free_List runs
    selfLoop->next = NULL;
    selfLoopList.Free_List();

    // 10 -> 20 -> 30 -> 40, with 40->next = 10 (cycle starts at head, length 4)
    list.Insert_At_Tail(10);
    list.Insert_At_Tail(20);
    list.Insert_At_Tail(30);
    list.Insert_At_Tail(40);
    Node* h1 = list.Get_Head();
    h1->next->next->next->next = h1;
    Print_Cycle_Info("Cycle starting at head (length 4)", list);
    h1->next->next->next->next = NULL;
    list.Free_List();

    // 10 -> 20 -> 30 -> 40 -> 50, with 50->next = 30 (cycle starts at 30, length 3)
    list.Insert_At_Tail(10);
    list.Insert_At_Tail(20);
    list.Insert_At_Tail(30);
    list.Insert_At_Tail(40);
    list.Insert_At_Tail(50);
    Node* h2 = list.Get_Head();
    Node* node30 = h2->next->next;
    Node* node50 = h2->next->next->next->next;
    node50->next = node30;
    Print_Cycle_Info("Cycle starting at 30 (length 3)", list);

    // Cleanly break cycle before destruction
    node50->next = NULL;
    list.Free_List();

    return 0;
}
