#include <bits/stdc++.h>
using namespace std;

class Node{
    public:
    int data;
    Node* next;
    Node* prev;
    Node(int data){
        this->data = data;
        this->next = NULL;
        this->prev = NULL;
    }
};

void Insert_At_Head(Node* &head, Node* &tail, int val){
    Node* v = new Node(val);
    v->next = head;
    if(head != NULL){
        head->prev = v;
    }
    else{
        tail = v;
    }
    head = v;
    return;
}

void Insert_At_Position(Node* &head, Node* &tail, int val, int pos){
    if(head == NULL || pos <= 0){
        Insert_At_Head(head, tail, val);
        return;
    }
    Node* v = new Node(val);
    Node* temp = head;
    for(int i = 0; i < pos - 1 && temp->next != NULL; i++){
        temp = temp->next;
    }
    v->next = temp->next;
    v->prev = temp;
    if(temp->next != NULL){
        temp->next->prev = v;
    }
    else{
        tail = v;
    }
    temp->next = v;
    return;
}

void Insert_At_Tail(Node* &head, Node* &tail, int val){
    Node* v = new Node(val);
    if(head == NULL){
        head = v;
        tail = v;
        return;
    }
    tail->next = v;
    v->prev = tail;
    tail = v;
    return;
}

void Delete_At_Head(Node* &head, Node* &tail){
    if(head == NULL){
        return;
    }
    Node* temp = head;
    head = head->next;
    if(head != NULL){
        head->prev = NULL;
    }
    else{
        tail = NULL;
    }
    delete temp;
    return;
}

void Delete_At_Tail(Node* &head, Node* &tail){
    if(head == NULL){
        return;
    }
    if(head->next == NULL){
        delete head;
        head = NULL;
        tail = NULL;
        return;
    }
    Node* temp = tail;
    tail = tail->prev;
    if(tail != NULL){
        tail->next = NULL;
    }
    delete temp;
    return;
}

void Delete_At_Position(Node* &head, Node* &tail, int pos){
    if(head == NULL || pos < 0){
        return;
    }
    if(pos == 0){
        Delete_At_Head(head, tail);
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
    temp->next = del->next;
    if(del->next != NULL){
        del->next->prev = temp;
    }
    else{
        tail = temp;
    }
    delete del;
    return;
}

void Print_List(Node* head, Node* tail){
    Node* temp = head;
    while(temp != NULL){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

void Reverse_Print(Node* head, Node* tail){
    Node* temp = tail;
    while(temp != NULL){
        cout << temp->data << " ";
        temp = temp->prev;
    }
    cout << endl;
}

void Reverse_List(Node* &head, Node* &tail){
    if(head == NULL){
        return;
    }
    Node* oldHead = head;
    Node* prv = NULL;
    Node* cur = head;
    Node* nxt = NULL;
    while(cur != NULL){
        nxt = cur->next;
        cur->next = prv;
        cur->prev = nxt;
        prv = cur;
        cur = nxt;
    }
    head = prv;
    tail = oldHead;
}

Node* Reverse_List_Recursive(Node* head, Node* &tail){
    if(head == NULL){
        tail = NULL;
        return NULL;
    }
    if(head->next == NULL){
        head->prev = NULL;
        tail = head;
        return head;
    }
    Node* nextNode = head->next;
    Node* newHead = Reverse_List_Recursive(nextNode, tail);
    nextNode->next = head;
    head->prev = nextNode;
    head->next = NULL;
    if(newHead != NULL && newHead != head){
        tail = head;
    }
    newHead->prev = NULL;
    return newHead;
}

void Free_List(Node* &head, Node* &tail){
    while(head != NULL){
        Delete_At_Head(head, tail);
    }
    tail = NULL;
}

int main() {
    Node* head = NULL;
    Node* tail = NULL;

    // 1. Empty list edge cases
    cout << "--- Empty list ---\n";
    Print_List(head, tail);
    Reverse_Print(head, tail);
    Delete_At_Head(head, tail);
    Delete_At_Tail(head, tail);
    Delete_At_Position(head, tail, 0);
    Reverse_List(head, tail);
    head = Reverse_List_Recursive(head, tail);
    Free_List(head, tail);
    cout << endl;

    // 2. Single-node insert and delete (head & tail)
    cout << "--- Single node ---\n";
    Insert_At_Head(head, tail, 10);
    Print_List(head, tail);
    Reverse_Print(head, tail);
    Delete_At_Tail(head, tail);
    Print_List(head, tail);

    Insert_At_Tail(head, tail, 20);
    Delete_At_Head(head, tail);
    Print_List(head, tail);
    cout << endl;

    // 3. Insertions at head, tail, and specific positions
    cout << "--- Insertions ---\n";
    Insert_At_Position(head, tail, 100, -1); // Clamps to head (pos <= 0)
    Insert_At_Head(head, tail, 5);         // 5, 100
    Insert_At_Tail(head, tail, 30);        // 5, 100, 30
    Insert_At_Position(head, tail, 15, 1); // 5, 15, 100, 30
    Insert_At_Position(head, tail, 99, 50);// Clamps to tail (pos >= length)
    Print_List(head, tail);
    Reverse_Print(head, tail);
    cout << endl;

    // 4. Deletions at head, tail, middle, and out-of-range positions
    cout << "--- Deletions ---\n";
    Delete_At_Position(head, tail, -2); // Invalid negative pos -> no-op
    Delete_At_Position(head, tail, 50); // Out of range -> no-op
    Delete_At_Head(head, tail);         // Removes 5 -> 15, 100, 30, 99
    Delete_At_Tail(head, tail);         // Removes 99 -> 15, 100, 30
    Delete_At_Position(head, tail, 1);  // Removes 100 -> 15, 30
    Print_List(head, tail);
    Reverse_Print(head, tail);
    cout << endl;

    // 5. Iterative reversal
    cout << "--- Iterative reverse ---\n";
    Insert_At_Tail(head, tail, 45);
    Insert_At_Tail(head, tail, 60);     // 15, 30, 45, 60
    Reverse_List(head, tail);           // 60, 45, 30, 15
    Print_List(head, tail);
    Reverse_Print(head, tail);
    cout << endl;

    // 6. Recursive reversal (including 1-node and multi-node)
    cout << "--- Recursive reverse ---\n";
    head = Reverse_List_Recursive(head, tail); // 15, 30, 45, 60
    Print_List(head, tail);
    Reverse_Print(head, tail);
    cout << endl;

    Node* singleHead = NULL;
    Node* singleTail = NULL;
    Insert_At_Head(singleHead, singleTail, 77);
    singleHead = Reverse_List_Recursive(singleHead, singleTail);
    Print_List(singleHead, singleTail);
    Reverse_Print(singleHead, singleTail);
    Free_List(singleHead, singleTail);
    cout << endl;
    // 7. Free remaining list
    cout << "--- Free list ---\n";
    Free_List(head, tail);
    Print_List(head, tail);
    Reverse_Print(head, tail);

    return 0;
}
