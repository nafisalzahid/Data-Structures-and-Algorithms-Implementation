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

void Print_List(Node* &head){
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

int main() {

    Node* head = NULL;

    cout << "1. Empty list operations:" << endl;
    Delete_At_Head(head);
    Delete_At_Tail(head);
    Delete_At_Position(head, 0);
    Reverse_List(head);
    head = Reverse_List_Recursive(head);
    Print_List(head); // Expected: (empty line)

    cout << "2. Single-node insert and delete tail:" << endl;
    Insert_At_Tail(head, 100);
    Print_List(head); // Expected: 100
    Delete_At_Tail(head);
    Print_List(head); // Expected: (empty line)

    cout << "3. Insert at head, tail, and position:" << endl;
    Insert_At_Head(head, 20);      // 20
    Insert_At_Head(head, 10);      // 10 -> 20
    Insert_At_Tail(head, 40);      // 10 -> 20 -> 40
    Insert_At_Position(head, 30, 2); // 10 -> 20 -> 30 -> 40
    Insert_At_Position(head, 50, 99); // Appends at end: 10 -> 20 -> 30 -> 40 -> 50
    Print_List(head); // Expected: 10 20 30 40 50

    cout << "4. Iterative reverse:" << endl;
    Reverse_List(head);
    Print_List(head); // Expected: 50 40 30 20 10

    cout << "5. Recursive reverse:" << endl;
    head = Reverse_List_Recursive(head);
    Print_List(head); // Expected: 10 20 30 40 50

    cout << "6. Delete at head, position, and tail:" << endl;
    Delete_At_Head(head);          // Removes 10 -> 20 30 40 50
    Delete_At_Position(head, 1);   // Removes index 1 (30) -> 20 40 50
    Delete_At_Position(head, 99);  // Out of range, no change -> 20 40 50
    Delete_At_Tail(head);          // Removes 50 -> 20 40
    Print_List(head); // Expected: 20 40

    return 0;
}
