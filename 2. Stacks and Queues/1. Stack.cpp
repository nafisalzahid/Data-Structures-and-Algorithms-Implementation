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

class LinkedListStack{
private:
    Node* head;
    int sz = 0;

public:
    LinkedListStack(){
        head = NULL;
    }

    int size(){
        return sz;
    }

    void push(int val) {
        Node* v = new Node(val);
        v->next = head;
        head = v;
        sz++;
    }

    void pop() {
        if (head == NULL) {
            return;
        }
        Node* temp = head;
        head = head->next;
        delete temp;
        sz--;
    }
    
    int top(){
        if(isEmpty()) throw std::underflow_error("Stack is empty\n");
        return head->data;
    }
    
    bool isEmpty(){
        return (head == NULL);
    }
    
    ~LinkedListStack() {
        while (!isEmpty()) {
            pop();
        }
    }
    
};

class ArrayStack{
    private:
    vector<int> stack;
    
    public:
    void push(int x){
        stack.push_back(x);
    }
    void pop(){
        if(isEmpty()){
            cout << "Already empty" << endl;
            return;
        }
        stack.pop_back();
    }
    int top(){
        if(isEmpty()) throw std::underflow_error("Stack is empty\n");
        return stack.back();
    }
    bool isEmpty(){
        return stack.empty();
    }
    int size(){
        return stack.size();
    }
};

int main() {
    cout << "=== Testing LinkedListStack ===" << endl;
    LinkedListStack llStack;
    cout << "Initially empty? " << (llStack.isEmpty() ? "Yes" : "No")
         << ", Size: " << llStack.size() << endl;

    llStack.push(10);
    llStack.push(20);
    llStack.push(30);
    cout << "After pushing 10, 20, 30 -> Top: " << llStack.top()
         << ", Size: " << llStack.size() << endl;

    llStack.pop();
    cout << "After 1 pop -> Top: " << llStack.top()
         << ", Size: " << llStack.size() << endl;

    llStack.pop();
    llStack.pop();
    llStack.pop(); // Extra pop on empty stack
    cout << "After popping all -> Empty? " << (llStack.isEmpty() ? "Yes" : "No")
         << ", Size: " << llStack.size() << endl;

    try {
        llStack.top();
    } catch (const std::underflow_error& e) {
        cout << "Caught expected exception on top(): " << e.what();
    }

    cout << "\n=== Testing ArrayStack ===" << endl;
    ArrayStack arrStack;
    cout << "Initially empty? " << (arrStack.isEmpty() ? "Yes" : "No")
         << ", Size: " << arrStack.size() << endl;

    arrStack.push(100);
    arrStack.push(200);
    cout << "After pushing 100, 200 -> Top: " << arrStack.top()
         << ", Size: " << arrStack.size() << endl;

    arrStack.pop();
    arrStack.pop();
    arrStack.pop(); // Prints "Already empty"
    cout << "After popping all -> Empty? " << (arrStack.isEmpty() ? "Yes" : "No")
         << ", Size: " << arrStack.size() << endl;

    try {
        arrStack.top();
    } catch (const std::underflow_error& e) {
        cout << "Caught expected exception on top(): " << e.what();
    }

    return 0;
}
