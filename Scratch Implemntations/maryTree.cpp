#include<iostream>
#include <vector>
using namespace std;

class MNode {
public:
    int data;                       
    vector<MNode*> children;      
    MNode(int val, int M) {
        data = val;
        children.resize(M, nullptr); 
    }
};

class MTree {
    int M; 
public:
    MNode* root;

    MTree(int m) {
        M = m;
        root = nullptr;
    }

    // CREATE NEW NODE
    MNode* createNode(int val) {
        return new MNode(val, M);
    }

    // INSERT A CHILD NODE 
    void insertChild(MNode* parent, int val) {
        if (!parent) return;
        for (int i = 0; i < M; i++) {
            if (parent->children[i] == nullptr) {
                parent->children[i] = createNode(val);
                return;
            }
        }
        cout << "PARENT ALREADY HAS " << M << " CHILDREN.\n";
    }

    // PREORDER TRAVERSAL (ROOT → CHILDREN)
    void preorder(MNode* node) {
        if (node == nullptr) return;
        cout << node->data << " ";
        for (auto child : node->children)
            preorder(child);
    }

    // TOTAL NODES IN M-ARY TREE
    int countNodes(MNode* node) {
        if (node == nullptr) return 0;
        int total = 1; // COUNT CURRENT NODE
        for (auto child : node->children)
            total += countNodes(child);
        return total;
    }
};
int main() {
    MTree tree(3);  
    tree.root = tree.createNode(1);  


    tree.insertChild(tree.root, 2);
    tree.insertChild(tree.root, 3);
    tree.insertChild(tree.root, 4);

    tree.insertChild(tree.root->children[0], 5);
    tree.insertChild(tree.root->children[0], 6);
    tree.insertChild(tree.root->children[0], 7);

    cout << "PREORDER TRAVERSAL: ";
    tree.preorder(tree.root);
    cout << endl;

    cout << "TOTAL NODES: " << tree.countNodes(tree.root) << endl;
    system("pause");
    return 0;
}


