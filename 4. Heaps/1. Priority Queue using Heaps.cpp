#include <bits/stdc++.h>
using namespace std;

class MaxHeap{
    private:
    vector<int> heap;
    void heapifyUp(int i){
        while(i > 0){
            int parent = (i - 1)/2;
            if(heap[i] > heap[parent]){
                swap(heap[i], heap[parent]);
                i = parent;
            }
            else break;
        }
    }
    void heapifyDown(int i, int n){
        while(true){
            int largest = i;
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            if(left < n && heap[left] > heap[largest]) largest = left;
            if(right < n && heap[right] > heap[largest]) largest = right;
            if(largest != i){
                swap(heap[i], heap[largest]);
                i = largest;
            }
            else break;
        }
    }
    public:
    void push(int val){
        heap.push_back(val);
        heapifyUp(heap.size() - 1);
    }
    void pop(){
        if(heap.empty()) return;
        heap[0] = heap.back();
        heap.pop_back();
        if(!heap.empty()) heapifyDown(0, heap.size());
    }
    int top(){
        return heap.front();
    }
    bool empty(){
        return heap.empty();
    }
    void build(const vector<int> &arr){
        heap = arr;
        for(int i = heap.size()/2 - 1; i >= 0; i--){
            heapifyDown(i, heap.size());
        }
    }
    void HeapSort(vector<int> &arr){
        int n = arr.size();
        if(n <= 1) return;
        MaxHeap temp;
        temp.heap = arr;
        for(int i = n/2 - 1; i >= 0; i--) temp.heapifyDown(i, n);
        for(int end = n - 1; end > 0; end--){
            swap(temp.heap[0], temp.heap[end]);
            temp.heapifyDown(0, end);
        }
        arr = temp.heap;
    }
};

int main() {
    MaxHeap mh;

    // 1. Check initial empty state
    cout << "Initially empty: " << (mh.empty() ? "Yes" : "No") << "\n";

    // 2. Test push and top (sifting up larger elements to root)
    int inserts[] = {15, 40, 10, 60, 25, 80, 5};
    for (int x : inserts) {
        mh.push(x);
    }

    cout << "After pushes -> top: " << mh.top()
         << ", empty: " << (mh.empty() ? "Yes" : "No") << "\n";

    // 3. Test pop order (should extract elements in descending order)
    cout << "Popping all elements: ";
    while (!mh.empty()) {
        cout << mh.top() << " ";
        mh.pop();
    }
    cout << "\nAfter popping all -> empty: " << (mh.empty() ? "Yes" : "No") << "\n\n";

    // 4. Test build() from an unsorted vector
    vector<int> raw = {12, 3, 19, 7, 25, 1, 14};
    mh.build(raw);

    cout << "After build() -> top: " << mh.top() << "\n";
    cout << "Extracting from built heap: ";
    while (!mh.empty()) {
        cout << mh.top() << " ";
        mh.pop();
    }
    cout << "\n\n";

    // 5. Test HeapSort (should sort ascending in place)
    vector<int> toSort = {42, 8, 99, 23, 4, 16, 15, 0, -5};
    mh.HeapSort(toSort);

    cout << "After HeapSort (ascending): ";
    for (int x : toSort) {
        cout << x << " ";
    }
    cout << "\n";

    return 0;
}
