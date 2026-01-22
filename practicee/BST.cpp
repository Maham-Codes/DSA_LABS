/*Implementation:
1. linked 
2. sequential using array (not effiecient/ used in heap - complete BT/ strict BT)*/

// class Node{
//     private:
//     int val;
//     Node *left;
//     Node *right;

//     public:
//     Node(int val){
//         this->val = val;
//     }
// };

// class BinaryTree{
//     Node *root;



// };

#include <iostream>
#include <iomanip>
using namespace std;

class Node {
public:
    int data;
    Node *left, *right;
    Node(int val) {
        data = val;
        left = right = nullptr;
    }
};

class BST {
    Node* root;
public:
    BST() { root = nullptr; }

    Node* insert(Node* node, int val) {
        if (!node) return new Node(val);
        if (val < node->data)
            node->left = insert(node->left, val);
        else if (val > node->data)
            node->right = insert(node->right, val);
        return node;
    }

    void insertValue(int val) { root = insert(root, val); }

    // ---------- TOP-TO-BOTTOM TREE DISPLAY ----------
    void printTree(Node* root, int space = 0, int height = 10) {
        if (root == nullptr)
            return;

        // Add space between levels
        space += height;

        // Process right child first
        printTree(root->right, space);

        // Print current node after spaces
        cout << endl;
        for (int i = height; i < space; i++)
            cout << " ";
        cout << root->data << "\n";

        // Process left child
        printTree(root->left, space);
    }

    void display() {
        cout << "\n\nBinary Search Tree (Top to Bottom View):\n\n";
        printTree(root);
        cout << endl;
    }

    void prettyDisplay(){
        prettyDisplay(root,0);
    }
    void prettyDisplay(Node *node, int indent=0){
        if(node == nullptr){
            return;
        }
        // Print right subtree first (appears on top)
    prettyDisplay(node->right, indent + 4);

    // Print current node
    if (indent > 0)
        cout << setw(indent) << " ";  // indentation
    cout << node->data << endl;

    // Print left subtree next (appears below)
    prettyDisplay(node->left, indent + 4);
    }
};

int main() {
    BST tree;
    int choice, value;

    cout << "==============================\n";
    cout << "     Binary Search Tree Demo\n";
    cout << "==============================\n";

    do {
        cout << "\nMenu:\n";
        cout << "1. Insert Node\n";
        cout << "2. Display Tree (Top-to-Bottom)\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            tree.insertValue(value);
            break;
        case 2:
            tree.prettyDisplay();
            break;
        case 3:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 3);

    return 0;
}
