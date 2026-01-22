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

    Node(){
       data = 0;
       left = right = nullptr;
         height = 0;
    }
     Node(int val){
       data = val;
       left = right = nullptr;
         height = 1;
    }
};

class BinarySearchTree{
    public:
    Node *root;

    BinarySearchTree(){
        root = nullptr;
    }
    int height(Node *node){
        if(node==nullptr)
        return 0;

        return node->height;
        
    }

    // TASK 2 - INSERT NEW NODE
    Node* insert(Node *node, int val){
        if(node == nullptr)
           return new Node(val);

        if(val < node->data)
        node->left = insert(node->left,val);
        else if(val > node->data)
        node->right = insert(node->right,val);
        else
        cout<<"duplicate value ignored."<<endl;

        node->height = max(height(node->left), height(node->right)) + 1;
        return node;
    }
    void insertValue(int val){
        root = insert(root, val);
    }

    pair<Node*, Node*> Search(Node *node, int value){
        Node *loc = node;
        Node *ploc = nullptr;

       while(loc != nullptr && loc->data != value){
        ploc = loc;

        if(value< loc->data){
           loc = loc->left;
        }
        else if(value> loc->data){ 
            loc = loc->right;
       }
    }       
     return {loc,ploc};
    } 

    void SearchValue(int value) {
    auto result = Search(root, value);
    Node* loc = result.first;
    Node* ploc = result.second;

    if (loc == nullptr && ploc == nullptr)
        cout << "Tree is empty. " << value << " would be the root.\n";
    else if (loc == nullptr)
        cout << value << " not found. Should be inserted under " << ploc->data << ".\n";
    else if (ploc == nullptr)
        cout << value << " found at root.\n";
    else
        cout << value << " found. Parent is " << ploc->data << ".\n";
}

   void insertWithoutDup(int value){
       auto result = Search(root, value);
       Node* loc = result.first;
       Node* ploc = result.second;
       if(loc != nullptr){
         cout << value << " already there. Parent is " << ploc->data << ".\n";
       }
       else{
        insert(root, value);
        cout << value << " added as child of parent " << ploc->data << ".\n";
       }
   }

   void smallestValue(){
    Node *node = root;
    while(node->left != nullptr){
          node = node->left;
    }
    cout<<"Smallest value in tree: "<<node->data<<endl;
   }

    void highestValue(){
    Node *node = root;
    while(node->right != nullptr){
          node = node->right;
    }
    cout<<"Highest value in tree: "<<node->data<<endl;
   }
   void printLeafNodes(Node *root){

         if(root == nullptr)
         return;

         if(root->right ==nullptr && root->left == nullptr){
            cout<<root->data<<" ";
            return;
         }
         printLeafNodes(root->left);
         printLeafNodes(root->right);
   }
int countLeafNodes(Node *root){
    int count = 0;
         if(root == nullptr)
         return 0;

         if(root->right ==nullptr && root->left == nullptr){
            cout<<root->data<<" ";
            return 1;
         }
         int lCount = countLeafNodes(root->left);
         int rCount = countLeafNodes(root->right);
         return lCount+rCount;
   }

   int countInternalNodes(Node *root){
    int count = 0;
         if(root == nullptr)
         return 0;

         if(root->right ==nullptr && root->left == nullptr){
            return 0;
         }

         return 1 + countInternalNodes(root->left) + countInternalNodes(root->right);
   }
    int getHeight(Node *node){
        if(node == nullptr)
         return -1;

         int lHeight = getHeight(node->left);
         int rHeight = getHeight(node->right);
         return 1+ max(lHeight, rHeight);
    }
    // Function to find height of subtree rooted at a given value
int getSubtreeHeightByValue(Node *root, int value) {
    if (root == nullptr)
        return -1; // value not found

    if (root->data == value)
        return getHeight(root); // calculate height from this node downwards

    if (value < root->data)
        return getSubtreeHeightByValue(root->left, value);
    else
        return getSubtreeHeightByValue(root->right, value);
}

    int calculateDepth(Node* root, int value, int depth = 0) {
    //empty tree or value not found
    if (root == nullptr)
        return -1;

     if(root->data == value)
     return depth;

     if(value< root->data){
        return calculateDepth(root->left, value, depth+1);
     }
     else
     return calculateDepth(root->right, value, depth+1);
    }

    //ss ps
    // Helper: Find minimum node
Node* minValueNode(Node* node) {
    Node* current = node;
    while (current && current->left != nullptr)
        current = current->left;
    return current;
}

// Helper: Find maximum node
Node* maxValueNode(Node* node) {
    Node* current = node;
    while (current && current->right != nullptr)
        current = current->right;
    return current;
}

// Find inorder successor
Node* findSuccessor(Node* root, int value) {
    Node* successor = nullptr;
    Node* current = root;

    while (current != nullptr) {
        if (value < current->data) {
            successor = current;
            current = current->left;
        }
        else if (value > current->data) {
            current = current->right;
        }
        else {
            // Node found
            if (current->right != nullptr)
                successor = minValueNode(current->right);
            break;
        }
    }
    return successor;
}

// Find inorder predecessor
Node* findPredecessor(Node* root, int value) {
    Node* predecessor = nullptr;
    Node* current = root;

    while (current != nullptr) {
        if (value > current->data) {
            predecessor = current;
            current = current->right;
        }
        else if (value < current->data) {
            current = current->left;
        }
        else {
            // Node found
            if (current->left != nullptr)
                predecessor = maxValueNode(current->left);
            break;
        }
    }
    return predecessor;
}
// Display the tree sideways
void displayTree(Node* root, int space = 0, int levelGap = 5) {
    if (root == nullptr)
        return;

    space += levelGap;

    // Print right child first
    displayTree(root->right, space);

    cout << endl;
    for (int i = levelGap; i < space; i++)
        cout << " ";
    cout << root->data << "\n";

    // Print left child
    displayTree(root->left, space);
}
    /* INORDER TRAVERSAL — Left → Root → Right  (prints in ascending order)      */ 

    void inorder(Node *node){
      if (node == nullptr) return;           
    inorder(node->left);                  
    cout << node->data << " ";            
    inorder(node->right);                  
    }

    void inorderTraversal(){
       
        inorder(root);   
        cout<<endl;
    }
       

   
     /* PREORDER TRAVERSAL — Root → Left → Right */ 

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
    
     /* POSTORDER TRAVERSAL — Left → Right → Root */ 
    void postorder(Node *node){
      if (node == nullptr) return;           
    postorder(node->left);                  
    postorder(node->right);                 
    cout << node->data << " ";             
    }

    void postorderTraversal(){
        
        postorder(root);   
        cout<<endl;
    }
/*---------------------------------------------------------
 DEMONSTRATION FUNCTION
----------------------------------------------------------*/

void demoBSTTraversals() {
    BinarySearchTree tree;
    int values[7] = {50, 30, 70, 20, 40, 60, 80};

    // Insert sample values
    cout << "Inserting values: ";
    for (int i = 0; i < 7; i++) {
        cout << values[i] << " ";
        tree.insertValue(values[i]);
    }

    // Traversals
    cout << "\nINORDER TRAVERSAL  (Left Root Right): ";
    tree.inorderTraversal();

    cout << "PREORDER TRAVERSAL (Root Left Right): ";
    tree.preorderTraversal();

    cout << "POSTORDER TRAVERSAL (Left Right Root): ";
    tree.postorderTraversal();

}


     };

int main(){
    BinarySearchTree bst;
    bst.insertValue(50);
    bst.insertValue(20);
    bst.insertValue(60);
    bst.insertValue(80);
    bst.insertValue(10);
    bst.insertValue(30);
    //cout << "\nBinary Search Tree Structure:\n";
    //bst.displayTree(bst.root);

    bst.demoBSTTraversals();
    //bst.SearchValue(10);
    //bst.insertWithoutDup(60);
    //bst.insertWithoutDup(40);

   // bst.smallestValue();
   // bst.highestValue();
   //cout << "Leaf Nodes: ";
  //  bst.printLeafNodes(bst.root); 
  //  cout<<"\nNumber of leaf nodes:"<<bst.countLeafNodes(bst.root)<<endl;
  // cout<<"Number of internal nodes:"<<bst.countInternalNodes(bst.root)<<endl;


    //   cout<<"Height of root:"<<bst.getHeight(bst.root)<<endl;
    //   cout << "Depth of node = " << bst.calculateDepth(bst.root, 80)<< endl;

    system("pause");
    return 0;
}


