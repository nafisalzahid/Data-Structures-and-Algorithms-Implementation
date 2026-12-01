#include <bits/stdc++.h>
using namespace std;

class Node{
public:
    int data; 
    Node* left;
    Node* right;
    
    Node(int v){
        data = v;
        left = NULL;
        right = NULL;
    }
};

void PreOrder_Recursive(Node* root){
    if(root){
        cout << root->data << " ";
        PreOrder_Recursive(root->left);
        PreOrder_Recursive(root->right);
    }
}

void InOrder_Recursive(Node* root){
    if(root){
        InOrder_Recursive(root->left);
        cout << root->data << " ";
        InOrder_Recursive(root->right);
    }
}

void PostOrder_Recursive(Node* root){
    if(root){
        PostOrder_Recursive(root->left);
        PostOrder_Recursive(root->right);
        cout << root->data << " ";
    }
}

void LevelOrder(Node* root){
    if(!root){
        cout << endl;
        return;
    }
    queue<Node*> q;
    q.push(root);
    while(!q.empty()){
        Node* temp = q.front();
        q.pop();
        cout << temp->data << " ";
        if(temp->left){
            q.push(temp->left);
        }
        if(temp->right){
            q.push(temp->right);
        }
    }
    cout << endl;
}

void PreOrder_Iterative(Node* root){
    if(!root){
        cout << endl;
        return;
    }
    stack<Node*> s;
    s.push(root);
    while(!s.empty()){
        Node* temp = s.top();
        cout << temp->data << " ";
        s.pop();
        if(temp->right){
            s.push(temp->right);
        }
        if(temp->left){
            s.push(temp->left);
        }
    }
    cout << endl;
}

void PostOrder_Iterative(Node* root){
    if(!root){
        cout << endl;
        return;
    }
    stack<Node*> s1, s2;
    s1.push(root);
    while(!s1.empty()){
        Node* temp = s1.top();
        s1.pop();
        s2.push(temp);
        if(temp->left){
            s1.push(temp->left);
        }
        if(temp->right){
            s1.push(temp->right);
        }
    }
    while(!s2.empty()){
        cout << s2.top()->data << " ";
        s2.pop();
    }
    cout << endl;
}

void InOrder_Iterative(Node* root){
    if(!root){
        cout << endl;
        return;
    }
    stack<Node*> s;
    Node* cur = root;
    while(cur != NULL || !s.empty()){
        while(cur != NULL){
            s.push(cur);
            cur = cur->left;
        }
        cur = s.top();
        s.pop();
        cout << cur->data << " ";
        cur = cur->right;
    }
    cout << endl;
}

int count_nodes(Node* root){
    if(!root) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

int count_leaf_nodes(Node* root){
    if(root == NULL) return 0;
    if(root->left == NULL && root->right == NULL) return 1;
    return count_leaf_nodes(root->left) + count_leaf_nodes(root->right);
}

int height(Node* root){
    if(!root) return 0;
    return 1 + max(height(root->left), height(root->right));
}

int diameter(Node* root){
    if(!root) return 0;
    int lh = height(root->left);
    int rh = height(root->right);
    int ld = diameter(root->left);
    int rd = diameter(root->right);
    return max({lh + rh, ld, rd});
}

pair<int, int> DiameterAndHeight(Node* root){
    if(!root) return {0, 0};
    pair<int, int> left = DiameterAndHeight(root->left);
    pair<int, int> right = DiameterAndHeight(root->right);
    int lh = left.second;
    int rh = right.second;
    int ld = left.first;
    int rd = right.first;
    pair<int, int> ans;
    ans.first = max({lh + rh, ld, rd});
    ans.second = 1 + max(lh, rh);
    return ans;
}

void mirror(Node* root){
    if(!root) return;
    swap(root->left, root->right);
    mirror(root->left);
    mirror(root->right);
}

void PostOrder_Free(Node* root){
    if(!root) return;
    PostOrder_Free(root->left);
    PostOrder_Free(root->right);
    delete root;
}

bool isBalanced(Node* root){
    if(!root) return true;
    int lh = height(root->left);
    int rh = height(root->right);
    if(abs(lh - rh) > 1) return false;
    return isBalanced(root->left) && isBalanced(root->right);
}

pair<bool, int> isBalanced_Efficient(Node* root){
    if(!root) return {true, 0};
    pair<bool, int> left = isBalanced_Efficient(root->left);
    pair<bool, int> right = isBalanced_Efficient(root->right);
    int lh = left.second;
    int rh = right.second;
    bool balanced = left.first && right.first && (abs(lh - rh) <= 1);
    return {balanced, 1 + max(lh, rh)};
}

int main() {
    /*
            1
           / \
          2   3
         / \   \
        4   5   6
           /
          7
    */
    Node* root = new Node(1);
    root->left = new Node(2);
    root->right = new Node(3);
    root->left->left = new Node(4);
    root->left->right = new Node(5);
    root->right->right = new Node(6);
    root->left->right->left = new Node(7);

    cout << boolalpha;

    cout << "=== Traversals ===" << endl;
    cout << "PreOrder Recursive:  ";
    PreOrder_Recursive(root);
    cout << endl;

    cout << "PreOrder Iterative:  ";
    PreOrder_Iterative(root);

    cout << "InOrder Recursive:   ";
    InOrder_Recursive(root);
    cout << endl;

    cout << "InOrder Iterative:   ";
    InOrder_Iterative(root);

    cout << "PostOrder Recursive: ";
    PostOrder_Recursive(root);
    cout << endl;

    cout << "PostOrder Iterative: ";
    PostOrder_Iterative(root);

    cout << "LevelOrder (BFS):    ";
    LevelOrder(root);

    cout << "\n=== Metrics & Checks ===" << endl;
    cout << "Total Nodes:          " << count_nodes(root) << endl;
    cout << "Leaf Nodes:           " << count_leaf_nodes(root) << endl;
    cout << "Height (nodes):       " << height(root) << endl;
    cout << "Diameter (edges):     " << diameter(root) << endl;

    pair<int, int> dh = DiameterAndHeight(root);
    cout << "DiameterAndHeight ->  Diameter (edges): " << dh.first
         << ", Height (nodes): " << dh.second << endl;

    cout << "isBalanced:           " << isBalanced(root) << endl;
    pair<bool, int> balEff = isBalanced_Efficient(root);
    cout << "isBalanced_Efficient -> Balanced: " << balEff.first
         << ", Height (nodes): " << balEff.second << endl;

    cout << "\n=== Mirror Test ===" << endl;
    mirror(root);
    cout << "LevelOrder after mirror: ";
    LevelOrder(root);
    cout << "InOrder after mirror:    ";
    InOrder_Iterative(root);
    cout << "Diameter after mirror:   " << DiameterAndHeight(root).first << endl;
    cout << "Balanced after mirror:   " << isBalanced_Efficient(root).first << endl;

    cout << "\n=== Edge Cases ===" << endl;
    Node* emptyTree = NULL;
    cout << "Empty -> Nodes: " << count_nodes(emptyTree)
         << ", Leaves: " << count_leaf_nodes(emptyTree)
         << ", Height: " << height(emptyTree)
         << ", Diameter: " << diameter(emptyTree)
         << ", Balanced: " << isBalanced_Efficient(emptyTree).first << endl;

    Node* singleNode = new Node(99);
    pair<int, int> sDH = DiameterAndHeight(singleNode);
    pair<bool, int> sBal = isBalanced_Efficient(singleNode);
    cout << "Single Node -> Nodes: " << count_nodes(singleNode)
         << ", Leaves: " << count_leaf_nodes(singleNode)
         << ", Diameter: " << sDH.first
         << ", Height: " << sDH.second
         << ", Balanced: " << sBal.first << endl;

    cout << "\n=== Memory Cleanup ===" << endl;
    PostOrder_Free(root);
    root = NULL;

    PostOrder_Free(singleNode);
    singleNode = NULL;

    PostOrder_Free(emptyTree);
    emptyTree = NULL;

    cout << "All trees freed cleanly. Root is NULL: " << (root == NULL) << endl;

    return 0;
}
