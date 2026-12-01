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


class LinkedListQueue{
private:
    Node* head;
    Node* tail;
    int sz = 0;

public:
    LinkedListQueue(){
        head = NULL;
        tail = NULL;
    }

    int size(){
        return sz;
    }

    void push(int val) {
        Node* v = new Node(val);
        sz++;
        if(head == NULL){
            head = v;
            tail = v;
            return;
        }
        tail->next = v;
        tail = v;
    }

    void pop() {
        if (head == NULL) {
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        sz--;
        if(head == NULL){
            tail = NULL;
        }
    }
    
    int front(){
        if(isEmpty()) throw std::underflow_error("Queue is empty\n");
        return head->data;
    }
    
    bool isEmpty(){
        return (head == NULL);
    }
    
    ~LinkedListQueue() {
        while (!isEmpty()) {
            pop();
        }
    }
};


class ArrayQueue{
    private:
    vector<int> queue;
    
    public:
    void push(int x){
        queue.push_back(x);
    }
    
    void pop(){
        if(isEmpty()){
            cout << "Already empty" << endl;
            return;
        }
        queue.erase(queue.begin());
    }
    
    int front(){
        if(isEmpty()) throw std::underflow_error("Queue is empty\n");
        return queue.front();
    }
    bool isEmpty(){
        return queue.empty();
    }
    int size(){
        return queue.size();
    }
};

int main() {
    cout << "=== Testing LinkedListQueue ===" << endl;
    LinkedListQueue llQueue;
    cout << "Initially empty? " << (llQueue.isEmpty() ? "Yes" : "No")
         << ", Size: " << llQueue.size() << endl;

    llQueue.push(10);
    llQueue.push(20);
    llQueue.push(30);
    cout << "After pushing 10, 20, 30 -> Front: " << llQueue.front()
         << ", Size: " << llQueue.size() << endl;

    llQueue.pop(); // Removes 10 (FIFO)
    cout << "After 1 pop -> Front: " << llQueue.front()
         << ", Size: " << llQueue.size() << endl;

    llQueue.pop(); // Removes 20
    llQueue.pop(); // Removes 30 -> head and tail become NULL
    llQueue.pop(); // Extra pop on empty queue -> safe no-op
    cout << "After draining -> Empty? " << (llQueue.isEmpty() ? "Yes" : "No")
         << ", Size: " << llQueue.size() << endl;

    // Re-push after draining to verify head and tail pointers both reset cleanly
    llQueue.push(40);
    cout << "After re-pushing 40 -> Front: " << llQueue.front()
         << ", Size: " << llQueue.size() << endl;

    llQueue.pop();
    try {
        llQueue.front(); // Should throw std::underflow_error
    } catch (const std::underflow_error& e) {
        cout << "Caught expected exception on front(): " << e.what();
    }

    cout << "\n=== Testing ArrayQueue ===" << endl;
    ArrayQueue arrQueue;
    cout << "Initially empty? " << (arrQueue.isEmpty() ? "Yes" : "No")
         << ", Size: " << arrQueue.size() << endl;

    arrQueue.push(100);
    arrQueue.push(200);
    arrQueue.push(300);
    cout << "After pushing 100, 200, 300 -> Front: " << arrQueue.front()
         << ", Size: " << arrQueue.size() << endl;

    arrQueue.pop(); // Removes 100
    cout << "After 1 pop -> Front: " << arrQueue.front()
         << ", Size: " << arrQueue.size() << endl;

    arrQueue.pop(); // Removes 200
    arrQueue.pop(); // Removes 300
    arrQueue.pop(); // Extra pop -> prints "Already empty"
    cout << "After draining -> Empty? " << (arrQueue.isEmpty() ? "Yes" : "No")
         << ", Size: " << arrQueue.size() << endl;

    try {
        arrQueue.front(); // Should throw std::underflow_error
    } catch (const std::underflow_error& e) {
        cout << "Caught expected exception on front(): " << e.what();
    }

    return 0;
}
