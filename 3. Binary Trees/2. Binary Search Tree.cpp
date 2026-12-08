#include <bits/stdc++.h>
using namespace std;

class Node{
    public:
    int data;
    Node* left;
    Node* right;
    Node(int v){
        this->data = v;
        left = NULL;
        right = NULL;
    }
};

void Insert_Element(Node* &root, int v){
    if(root == NULL){
        root = new Node(v);
        return;
    }
    if(v < root->data) Insert_Element(root->left, v);
    else if (v > root->data) Insert_Element(root->right, v);
}

Node* Find_Element(Node* root, int v){
    if(root == NULL) return NULL;
    if(root->data == v) return root;
    if(v < root->data) return Find_Element(root->left, v);
    else if (v > root->data) return Find_Element(root->right, v);
}

Node* Min_Element(Node* root){
    if(root == NULL) return NULL;
    else if(root->left == NULL) return root;
    else return Min_Element(root->left);
}

Node* Max_Element(Node* root){
    if(root == NULL) return NULL;
    else if(root->right == NULL) return root;
    else return Max_Element(root->right);
}

void Delete_Element(Node* &root, int v){
    if(root == NULL) return;
    if(v < root->data) Delete_Element(root->left, v);
    else if(v > root->data) Delete_Element(root->right, v);
    else{
        if(root->left == NULL){
            Node* temp = root;
            root = root->right;
            delete temp;
        }
        else if(root->right == NULL){
            Node* temp = root;
            root = root->left;
            delete temp;
        }
        else{
            Node* temp = Max_Element(root->left);
            root->data = temp->data;
            Delete_Element(root->left, root->data);
        }
    }
}

bool is_Valid_BST(Node* root, long long minVal=LLONG_MIN, long long maxVal = LLONG_MAX){
    if(root == NULL) return true;
    if(root->data <= minVal || root->data >= maxVal) return false;
    return is_Valid_BST(root->left, minVal, root->data) && is_Valid_BST(root->right, root->data, maxVal);
}

Node* Inorder_Predecessor(Node* root, int v){
    Node* curr = root;
    Node* pred = NULL;
    while(curr != NULL){
        if(v > curr->data){
            pred = curr;
            curr = curr->right;
        }
        else if(v < curr->data){
            curr = curr->left;
        }
        else{
            if(curr->left != NULL){
                pred = Max_Element(curr->left);
            }
            break;
        }
    }
    return pred;
}

Node* Inorder_Successor(Node* root, int v){
    Node* curr = root;
    Node* succ = NULL;
    while(curr != NULL){
        if(v < curr->data){
            succ = curr;
            curr = curr->left;
        }
        else if(v > curr->data){
            curr = curr->right;
        }
        else{
            if(curr->right != NULL){
                succ = Min_Element(curr->right);
            }
            break;
        }
    }
    return succ;
}

void Print_Inorder(Node* root) {
    if (root == NULL) return;
    Print_Inorder(root->left);
    cout << root->data << " ";
    Print_Inorder(root->right);
}

int main() {
    Node* root = NULL;
    int keys[] = {50, 30, 70, 20, 40, 60, 80};

    // 1. Insert_Element & is_Valid_BST
    for (int k : keys) {
        Insert_Element(root, k);
    }

    cout << "Inorder after inserts: ";
    Print_Inorder(root);
    cout << "\nIs valid BST: " << (is_Valid_BST(root) ? "Yes" : "No") << "\n\n";

    // 2. Min_Element & Max_Element
    Node* minNode = Min_Element(root);
    Node* maxNode = Max_Element(root);
    cout << "Min: " << (minNode ? to_string(minNode->data) : "NULL") << "\n";
    cout << "Max: " << (maxNode ? to_string(maxNode->data) : "NULL") << "\n\n";

    // 3. Find_Element (present and absent keys)
    int targets[] = {40, 99};
    for (int t : targets) {
        Node* found = Find_Element(root, t);
        cout << "Find " << t << ": " << (found ? "Found (" + to_string(found->data) + ")" : "NULL") << "\n";
    }
    cout << "\n";

    // 4. Inorder_Predecessor & Inorder_Successor
    int queryKeys[] = {20, 40, 50, 60, 80};
    for (int q : queryKeys) {
        Node* pred = Inorder_Predecessor(root, q);
        Node* succ = Inorder_Successor(root, q);
        cout << "Key " << q
             << " -> Pred: " << (pred ? to_string(pred->data) : "NULL")
             << ", Succ: " << (succ ? to_string(succ->data) : "NULL") << "\n";
    }
    cout << "\n";

    // 5. Delete_Element: leaf (20), one child (30 after removing 20, or 70 with two children)
    Delete_Element(root, 20); // Leaf node
    cout << "After deleting 20 (leaf): ";
    Print_Inorder(root);
    cout << " | Valid: " << (is_Valid_BST(root) ? "Yes" : "No") << "\n";

    Delete_Element(root, 30); // Now has only right child (40)
    cout << "After deleting 30 (one child): ";
    Print_Inorder(root);
    cout << " | Valid: " << (is_Valid_BST(root) ? "Yes" : "No") << "\n";

    Delete_Element(root, 50); // Root with two children (uses inorder predecessor 40)
    cout << "After deleting 50 (two children): ";
    Print_Inorder(root);
    cout << " | Valid: " << (is_Valid_BST(root) ? "Yes" : "No") << "\n";

    return 0;
}
