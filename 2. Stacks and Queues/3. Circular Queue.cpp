#include <bits/stdc++.h>
using namespace std;

class CircularQueue {
private:
    int frontIdx = 0;
    int rearIdx = 0;
    int capacity;
    int sz = 0;
    vector<int> queue;

public:
    CircularQueue(int cap) {
        if (cap <= 0) {
            throw invalid_argument("Capacity must be positive\n");
        }
        capacity = cap;
        queue.resize(capacity);
    }

    bool isEmpty() {
        return (sz == 0);
    }

    bool isFull() {
        return (sz == capacity);
    }

    int size() {
        return sz;
    }

    void push(int x) {
        if (isFull()) {
            throw overflow_error("Queue is full\n");
        }
        queue[rearIdx] = x;
        rearIdx = (rearIdx + 1) % capacity;
        sz++;
    }

    void pop() {
        if (isEmpty()) {
            cout << "Already empty" << endl;
            return;
        }
        frontIdx = (frontIdx + 1) % capacity;
        sz--;
    }

    int front() {
        if (isEmpty()) {
            throw underflow_error("Queue is empty\n");
        }
        return queue[frontIdx];
    }
};



int main() {
    CircularQueue cq(3);

    cout << "Initially empty? " << (cq.isEmpty() ? "Yes" : "No")
         << ", Size: " << cq.size() << endl;

    // Fill to capacity (3)
    cq.push(10);
    cq.push(20);
    cq.push(30);
    cout << "After pushing 10, 20, 30 -> Front: " << cq.front()
         << ", Size: " << cq.size()
         << ", Full? " << (cq.isFull() ? "Yes" : "No") << endl;

    // Test overflow on full queue
    try {
        cq.push(40);
    } catch (const overflow_error& e) {
        cout << "Caught expected overflow: " << e.what();
    }

    // Pop two elements and push two more to force wrap-around
    cq.pop(); // Removes 10
    cq.pop(); // Removes 20
    cout << "After 2 pops -> Front: " << cq.front()
         << ", Size: " << cq.size() << endl;

    cq.push(40); // Wraps around
    cq.push(50); // Wraps around; front is still 30
    cout << "After pushing 40, 50 -> Front: " << cq.front()
         << ", Size: " << cq.size()
         << ", Full? " << (cq.isFull() ? "Yes" : "No") << endl;

    // Drain remaining elements (30, 40, 50)
    while (!cq.isEmpty()) {
        cout << "Popping front: " << cq.front() << endl;
        cq.pop();
    }

    // Extra pop on empty queue
    cq.pop(); // Prints "Already empty"

    // Test underflow on empty queue
    try {
        cq.front();
    } catch (const underflow_error& e) {
        cout << "Caught expected underflow: " << e.what();
    }

    return 0;
}
