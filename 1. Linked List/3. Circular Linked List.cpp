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

Node* Get_last_node(Node* &head){
    Node* last_node = head;
    while(last_node->next != head){
        last_node = last_node->next;
    }
    return last_node;
}

void Insert_At_End(Node* &head, int val){
    Node* v = new Node(val);
    if(head == NULL){
        head = v;
        v->next = head;
        return;
    }
    Node* last_node = Get_last_node(head);
    last_node->next = v;
    v->next = head;
}

void Insert_At_Beginning(Node* &head, int val){
    Node* v = new Node(val);
    if(head == NULL){
        head = v;
        v->next = head;
        return;
    }
    Node* last_node = Get_last_node(head);
    last_node->next = v;
    v->next = head;
    head = v;
}

void Insert_At_Position(Node* &head, int val, int pos){
    if(head == NULL || pos <= 0){
        Insert_At_Beginning(head, val);
        return;
    }
    Node* v = new Node(val);
    Node* temp = head;
    for(int i = 0; i < pos - 1 && temp->next != head; i++){
        temp = temp->next;
    }
    v->next = temp->next;
    temp->next = v;
    return;
}

void Delete_At_Head(Node* &head){
    if(head == NULL){
        return;
    }
    if(head->next == head){
        delete head;
        head = NULL;
        return;
    }
    Node* temp = head;
    Node* last_node = Get_last_node(head);
    last_node->next = head->next;
    head = last_node->next;
    delete temp;
}

void Delete_At_End(Node* &head){
    if(head == NULL){
        return;
    }
    if(head->next == head){
        delete head;
        head = NULL;
        return;
    }
    Node* last_node = Get_last_node(head);
    Node* temp = head;
    while(temp->next != last_node){
        temp = temp->next;
    }
    temp->next = last_node->next;
    delete last_node;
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
    for(int i = 0; i < pos - 1 && temp->next != head; i++){
        temp = temp->next;
    }
    if(temp->next == head){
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
    if(temp == NULL){
        return;
    }
    if(temp->next == temp){
        cout << temp->data << endl;
        return;
    }
    while(temp->next != head){
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << temp->data << endl;
    return;
}

void Reverse_List(Node* &head){
    if(head == NULL || head->next == head){
        return;
    }
    Node* prev = head;
    Node* cur = head->next;
    Node* nxt = NULL;
    while(cur != head){
        nxt = cur->next;
        cur->next = prev;
        prev = cur;
        cur = nxt;
    }
    head->next = prev;
    head = prev;
}

Node* Recursive_Reverse_Helper(Node* cur, Node* tail){
    if(cur->next == tail){
        return tail;
    }
    Node* newHead = Recursive_Reverse_Helper(cur->next, tail);
    cur->next->next = cur;
    cur->next = tail;
    return newHead;
}

Node* Reverse_List_Recursive(Node* head){
    if(head == NULL || head->next == head){
        return head;
    }
    Node* tail = Get_last_node(head);
    return Recursive_Reverse_Helper(head, tail);
}

void Free_List(Node* &head){
    while(head != NULL){
        Delete_At_Head(head);
    }
}

int main() {
    Node* head = NULL;

    // 1. Edge cases on an empty list
    Print_List(head);
    Delete_At_Head(head);
    Delete_At_End(head);
    Delete_At_Position(head, 0);
    Reverse_List(head);
    head = Reverse_List_Recursive(head);
    cout << endl;

    // 2. Single-node list and single-node deletions
    Insert_At_End(head, 10);
    cout << "Single node: ";
    Print_List(head);
    cout << endl;

    Delete_At_Head(head);
    cout << "After deleting single head (expect empty): ";
    Print_List(head);
    cout << endl;

    // 3. Insertions at beginning, end, and 0-based positions
    Insert_At_Beginning(head, 20); // 20
    Insert_At_End(head, 40);       // 20 -> 40
    Insert_At_Position(head, 10, 0); // 10 -> 20 -> 40
    Insert_At_Position(head, 30, 2); // 10 -> 20 -> 30 -> 40
    Insert_At_Position(head, 50, 99); // clamps to end: 10 -> 20 -> 30 -> 40 -> 50
    cout << "After insertions: ";
    Print_List(head);
    cout << endl;

    // 4. Deletions at head, end, position, and out-of-bounds index
    Delete_At_Head(head);       // 20 -> 30 -> 40 -> 50
    Delete_At_End(head);        // 20 -> 30 -> 40
    Delete_At_Position(head, 1); // 20 -> 40
    Delete_At_Position(head, 10); // out-of-bounds: no change (20 -> 40)
    cout << "After deletions: ";
    Print_List(head);
    cout << endl;

    // 5. Iterative and recursive reversals
    Insert_At_End(head, 60);    // 20 -> 40 -> 60
    Reverse_List(head);         // 60 -> 40 -> 20
    cout << "After iterative reverse: ";
    Print_List(head);
    cout << endl;

    head = Reverse_List_Recursive(head); // 20 -> 40 -> 60
    cout << "After recursive reverse: ";
    Print_List(head);
    cout << endl;

    // 6. Clean up remaining nodes
    Free_List(head);
    return 0;
}
