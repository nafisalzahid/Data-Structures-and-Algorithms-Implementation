#include <bits/stdc++.h>
using namespace std;

class Node{
    public:
    int data;
    Node* next;
    Node(int data){
        this->data = data;
        this->next = NULL;
    }
};

void Insert_At_Head(Node* &head, int val){
    Node* v = new Node(val);
    v->next = head;
    head = v;
    return;
}

void Insert_At_Position(Node* &head, int val, int pos){
    if(head == NULL || pos <= 1){
        Insert_At_Head(head, val);
        return;
    }
    Node* v = new Node(val);
    Node* temp = head;
    for(int i = 0; i < pos - 1 && temp->next != NULL; i++){
        temp = temp->next;
    }
    v->next = temp->next;
    temp->next = v;
    return;
}

void Insert_At_Tail(Node* &head, int val){
    if(head == NULL){
        Insert_At_Head(head, val);
        return;
    }
    Node* v = new Node(val);
    Node* temp = head;
    while(temp->next != NULL){
        temp = temp->next;
    }
    temp->next = v;
    v->next = NULL;
    return;
}

void Delete_At_Head(Node* &head){
    if(head == NULL){
        return;
    }
    Node* temp = head;
    head = head->next;
    delete temp;
    return;
}

void Delete_At_Tail(Node* &head){
    if(head == NULL){
        return;
    }
    if(head->next == NULL){
        delete head;
        head = NULL;
        return;
    }
    Node* temp = head;
    while(temp->next->next != NULL){
        temp = temp->next;
    }
    Node* del = temp->next;
    temp->next = NULL;
    delete del;
    return;
}

void Delete_At_Position(Node* &head, int pos){
    if(head == NULL || pos < 0){
        return;
    }
    if(pos == 0){
        Delete_At_Head(head);
        return;
    }
    Node* temp = head;
    for(int i = 0; i < pos - 1 && temp->next != NULL; i++){
        temp = temp->next;
    }
    if(temp->next == NULL){
        return;
    }
    Node* del = temp->next;
    temp->next = temp->next->next;
    delete del;
    del = NULL;
    return;
}

void Print_List(Node* head){
    Node* temp = head;
    while(temp != NULL){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
    return;
}

void Reverse_List(Node* &head){
    if(head == NULL){
        return;
    }
    Node* prev = NULL;
    Node* cur = head;
    Node* nxt = NULL;
    while(cur != NULL){
        nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    head = prev;
}

Node* Reverse_List_Recursive(Node* head){
    if(head == NULL || head->next == NULL){
        return head;
    }
    Node* newHead = Reverse_List_Recursive(head->next);
    head->next->next = head;
    head->next = NULL;
    return newHead;
}

void Floyd_Cycle_Finding(Node* head){
    Node* slowptr = head;
    Node* fastptr = head;
    while(fastptr != NULL && fastptr->next != NULL){
        slowptr = slowptr->next;
        fastptr = fastptr->next->next;
        if(slowptr == fastptr){
            cout << "Cycle Found" << endl;
            return;
        }
    }
    cout << "No Cycle Found" << endl;
    return;
}

Node* Cycle_Starting_Node(Node* head){
    Node* slowptr = head;
    Node* fastptr = head;
    bool cycle = false;
    while(fastptr != NULL && fastptr->next != NULL){
        slowptr = slowptr->next;
        fastptr = fastptr->next->next;
        if(slowptr == fastptr){
            cycle = true;
            break;
        }
    }
    if(cycle){
        slowptr = head;
        while(fastptr != slowptr){
            fastptr = fastptr->next;
            slowptr = slowptr->next;
        }
        return slowptr;
    }
    else{
        return NULL;
    }
}

int Cycle_Length(Node* head){
    Node* starting_node = Cycle_Starting_Node(head);
    if(starting_node == NULL){
        return 0;
    }
    Node* temp = starting_node->next;
    int length = 1;
    while(temp != NULL && temp != starting_node){
        temp = temp->next;
        length++;
    }
    return length;
}

void Free_List(Node* &head){
    while(head != NULL){
        Delete_At_Head(head);
    }
    return;
}

void Print_Cycle_Info(const string& label, Node* head) {
    cout << "--- " << label << " ---" << endl;
    Floyd_Cycle_Finding(head);
    Node* start = Cycle_Starting_Node(head);
    cout << "Cycle start: " << (start ? to_string(start->data) : "NULL") << endl;
    cout << "Cycle length: " << Cycle_Length(head) << endl;
}

int main() {
    Node* head = NULL;

    // 1. Empty list edge cases
    cout << "=== 1. Empty List ===" << endl;
    Delete_At_Head(head);
    Delete_At_Tail(head);
    Delete_At_Position(head, 0);
    Delete_At_Position(head, 3);
    Reverse_List(head);
    head = Reverse_List_Recursive(head);
    Print_List(head);
    Print_Cycle_Info("Empty cycle check", head);
    cout << endl;

    // 2. Single-node edge cases (insert, reverse, delete)
    cout << "\n=== 2. Single Node ===" << endl;
    Insert_At_Position(head, 10, 5); // Empty list inserts at head
    Print_List(head);                // 10
    Reverse_List(head);
    Print_List(head);                // 10
    head = Reverse_List_Recursive(head);
    Print_List(head);                // 10
    Delete_At_Tail(head);
    Print_List(head);                // (empty)

    Insert_At_Tail(head, 20);
    Delete_At_Head(head);
    Print_List(head);                // (empty)
    cout << endl;

    // 3. Insertions (head, tail, valid pos, negative/0 pos, out-of-bounds pos)
    cout << "\n=== 3. Insertions ===" << endl;
    Insert_At_Head(head, 20);        // 20
    Insert_At_Head(head, 10);        // 10 -> 20
    Insert_At_Tail(head, 40);        // 10 -> 20 -> 40
    Insert_At_Position(head, 30, 2); // 10 -> 20 -> 30 -> 40
    Insert_At_Position(head, 5, -1); // pos <= 1 inserts at head: 5 -> 10 -> 20 -> 30 -> 40
    Insert_At_Position(head, 50, 99);// Large pos appends at tail: 5 -> 10 -> 20 -> 30 -> 40 -> 50
    Print_List(head);
    cout << endl;

    // 4. Iterative and recursive reversal
    cout << "\n=== 4. Reversals ===" << endl;
    Reverse_List(head);
    Print_List(head);                // 50 40 30 20 10 5
    head = Reverse_List_Recursive(head);
    Print_List(head);                // 5 10 20 30 40 50
    cout << endl;

    // 5. Deletions (head, middle pos, tail, negative/out-of-bounds pos)
    cout << "\n=== 5. Deletions ===" << endl;
    Delete_At_Head(head);          // Removes 5 -> 10 20 30 40 50
    Delete_At_Position(head, 2);   // Removes index 2 (30) -> 10 20 40 50
    Delete_At_Position(head, -2);  // Invalid negative pos -> no change
    Delete_At_Position(head, 99);  // Out-of-range pos -> no change
    Delete_At_Tail(head);          // Removes 50 -> 10 20 40
    Print_List(head);
    Print_Cycle_Info("Acyclic list", head);

    Free_List(head);


    // 6. Cycle cases: single-node self-loop, cycle at head, cycle in middle
    cout << "\n=== 6. Cycle Cases ===" << endl;
    Node* selfLoop = new Node(1);
    selfLoop->next = selfLoop;
    Print_Cycle_Info("Self-loop (1 -> 1)", selfLoop);
    // Break cycle before freeing so Free_List doesn't loop infinitely
    selfLoop->next = NULL;
    Free_List(selfLoop);
    cout << endl;
    // 10 -> 20 -> 30 -> 40, with 40->next = 10 (cycle starts at head, length 4)
    Insert_At_Tail(head, 10);
    Insert_At_Tail(head, 20);
    Insert_At_Tail(head, 30);
    Insert_At_Tail(head, 40);
    head->next->next->next->next = head;
    Print_Cycle_Info("Cycle starting at head (length 4)", head);
    head->next->next->next->next = NULL;
    Free_List(head);
    cout << endl;
    // 10 -> 20 -> 30 -> 40 -> 50, with 50->next = 30 (cycle starts at 30, length 3)
    Insert_At_Tail(head, 10);
    Insert_At_Tail(head, 20);
    Insert_At_Tail(head, 30);
    Insert_At_Tail(head, 40);
    Insert_At_Tail(head, 50);
    Node* node30 = head->next->next;
    Node* node50 = head->next->next->next->next;
    node50->next = node30;
    Print_Cycle_Info("Cycle starting at 30 (length 3)", head);

    // Cleanly break cycle before exit
    node50->next = NULL;
    Free_List(head);
    cout << endl;
    return 0;
}
