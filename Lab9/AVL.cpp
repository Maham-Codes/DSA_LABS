#include<iostream>
#include<algorithm>
#include<cmath>

using namespace std;
class Node{
public:
    int data;
    Node *left;
    Node *right;
    int height;

     Node(int val){
       data = val;
       left = right = nullptr;
       height = 1;
    }
};

class AVLTree{
    public:
    Node *root;

    AVLTree(){
        root = nullptr;
    }
    int height(Node *node){
        if(node==nullptr)
        return 0;
        return node->height;   
    }

     //balance factor
    bool getBalanceFactor(Node *node){
        if(node==nullptr)
        return true;

        return height(node->left) - height(node->right);
    }

    //rotations
    Node* rightRot(Node *y){
        Node *x = y->left;
        Node *T2 = x->right;
        //Perform rotation
        x->right = y;
        y->left = T2;

        y->height = max(height(y->left),height(y->right))+1;
        x->height = max(height(x->left),height(x->right))+1;

        return x;
    }

    Node* leftRot(Node *x){
        Node *y = x->right;
        Node *T2 = y->left;
        //Perform rotation
        y->left = x;
        x->right = T2;

        y->height = max(height(y->left),height(y->right))+1;
        x->height = max(height(x->left),height(x->right))+1;

        return y;
    }


    //  insert node
    Node* insert(Node *node, int val){
        if(node == nullptr)
           return new Node(val);

        if(val < node->data)
        node->left = insert(node->left,val);
        else if(val > node->data)
        node->right = insert(node->right,val);
        else{
        cout<<"duplicate value ignored."<<endl;
        return node;
        }
       //update height
        node->height = max(height(node->left),height(node->right)) + 1;

        //get balance
        int balance = getBalanceFactor(node);

        //if not balnced -> rotate

        // Case 1: Left Left (LL)
        if(balance>1 && val < node->left->data)
        return rightRot(node);

         // Case 2: Left Right (LR)
        if(balance<-1 && val > node->left->data){
         root->left = leftRot(root->left);
         return rightRot(root);

        }
         // Case 1: Right Right (RR)
        if(balance>1 && val < node->right->data)
        return leftRot(node);

         // Case 1: Right Left (LL)
        if(balance<-1 && val < node->right->data){
         root->right = rightRot(root->left);
         return leftRot(root);
        }

        return node;
    }
    
    void insertValue(int val){
        root = insert(root, val);
    }

    // min value find
    Node* findMin(Node* node) {
        while (node && node->left != nullptr)
            node = node->left;
        return node;
    }

    // delete
    Node* deleteNode(Node* node, int key) {
        if (node == nullptr)
            return node;

        // Step 1: Search for the key
        if (key < node->data)
            node->left = deleteNode(node->left, key);
        else if (key > node->data)
            node->right = deleteNode(node->right, key);
        else {
            // Node found

            // Case 1: No child
            if (node->left == nullptr && node->right == nullptr) {
                delete node;
                return nullptr;
            }
            // Case 2: One child
            else if (node->left == nullptr) {
                Node* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node* temp = node->left;
                delete node;
                return temp;
            }
            // Case 3: Two children
            else {
                Node* successor = findMin(node->right);
                node->data = successor->data;
                node->right = deleteNode(node->right, successor->data);
            }
        }
                // If tree has only one node
        if (!root) return root;

        // Update height
        root->height = 1 + max(height(root->left), height(root->right));

        // Check balance
        int balance = getBalanceFactor(root);

        // Rebalance
        // LL
        if (balance > 1 && getBalanceFactor(root->left) >= 0)
            return rightRot(root);

        // LR
        if (balance > 1 && getBalanceFactor(root->left) < 0) {
            root->left = leftRot(root->left);
            return rightRot(root);
        }

        // RR
        if (balance < -1 && getBalanceFactor(root->right) <= 0)
            return leftRot(root);

        // RL
        if (balance < -1 && getBalanceFactor(root->right) > 0) {
            root->right = rightRot(root->right);
            return leftRot(root);
        }

        return node;
    }

    void deleteValue(int key) {
        root = deleteNode(root, key);
    }

    //PREORDER TRAVERSAL — Root → Left → Right 
    void preorder(Node *node){
      if (node == nullptr) return;           
    cout << node->data << " ";            
    preorder(node->left);                
    preorder(node->right);                  
    }

    void preorderTraversal(){
       
        preorder(root);   
        cout<<endl;
    }
    
    void display() {
        cout << "Preorder traversal: ";
        preorder(root);
        cout << endl;
    }      
};



int main() {
    AVLTree tree;

    cout << "Insertion:\n";
    tree.insertValue(10);
    tree.display();
    tree.insertValue(20);
    tree.display();
    tree.insertValue(30);  //rotation
    tree.display();

    cout << "\nDeletion:\n";
    tree.deleteValue(20);
    tree.display();

    system("Pause");
    return 0;
}
