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
        node->height = max(height(node->left),height(node->right)) + 1;

        // Update height after deletion to keep stored heights correct
        node->height = max(height(node->left), height(node->right)) + 1;
        return node;
    }
    
    void insertValue(int val){
        root = insert(root, val);
    }
    //balance tree check
    bool balancedTree(){
       return balancedTree(root);
    }
    bool balancedTree(Node *node){
        if(node==nullptr)
        return true;

        return std::abs(height(node->left) - height(node->right)) <= 1 && balancedTree(node->left) && balancedTree(node->right);
    }

    //populate using array

    void populate(int nums[], int size){
        for(int i=0; i< size ;i++){
            insertValue(nums[i]);
        }
    }
    void populateSortedArray(int nums[], int size){
        populateSortedArray(nums , 0, size);
    }
     void populateSortedArray(int nums[],int start, int end){
        if(start>=end)
        return;
        int mid = (start+end)/2;
            insertValue(nums[mid]);
            populateSortedArray(nums , start, mid);
            populateSortedArray(nums , mid+1, end);
    }

    /* TASK 3 - TRAVERSAL
       INORDER TRAVERSAL — Left → Root → Right
       (prints in ascending order)            */ 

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
       

   
     /* TASK 3 - TRAVERSAL
        PREORDER TRAVERSAL — Root → Left → Right */ 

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
    
     /* TASK 3 - TRAVERSAL
          POSTORDER TRAVERSAL — Left → Right → Root */ 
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

    /*TASK 4 - DELETE NODE*/

    // MIN - Helper Function
    Node* findMin(Node* node) {
        while (node && node->left != nullptr)
            node = node->left;
        return node;
    }

    /*
        DELETE — removes a value from BST*/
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
        return node;
    }

    void deleteValue(int key) {
        root = deleteNode(root, key);
    }      
};
/*---------------------------------------------------------
    TASK 5 - TESTING FUNCTION
    Tests the BST automatically with arrays of sizes
    10, 20, and 100 to verify correct behavior.
----------------------------------------------------------*/

void testBST() {
    cout << "\n=====================================\n";
    cout << "        TASK 5: BST Testing\n";
    cout << "=====================================\n";

    // ----- Test 1: Small (10 elements) ---
    BinarySearchTree tree1;
    int arr1[10] = {50, 30, 70, 20, 40, 60, 80, 10, 35, 65};
    for (int i = 0; i < 10; i++)
        tree1.insertValue(arr1[i]);

    cout << "\n--- TEST 1: 10 Elements ---\n";
    cout << "Inorder Traversal (Sorted): ";
    tree1.inorderTraversal();


    // ----- Test 2: Medium (20 elements) --
    BinarySearchTree tree2;
    int arr2[20] = {15, 10, 20, 8, 12, 18, 25, 5, 9, 11, 13,
                    17, 19, 23, 27, 6, 16, 21, 22, 30};
    for (int i = 0; i < 20; i++)
        tree2.insertValue(arr2[i]);

    cout << "\n--- TEST 2: 20 Elements ---\n";
    cout << "Inorder Traversal (Sorted): ";
    tree2.inorderTraversal();


    // ----- Test 3: Large (100 elements) --
    BinarySearchTree tree3;
    for (int i = 1; i <= 100; i++)
        tree3.insertValue(i);

    cout << "\n--- TEST 3: 100 Sequential Elements ---\n";
    cout << "Inorder Traversal (Sorted): ";
    tree3.inorderTraversal();

    cout << "\nTesting completed successfully!\n";
}


//MENU
int main() {
    BinarySearchTree tree;
    int choice, value;

    cout << "=============================\n";
    cout << "  Binary Search Tree (BST)\n";
    cout << "=============================\n";

    do {
        cout << "\nMenu Options:\n";
        cout << "1. Insert new data\n";
        cout << "2. In-Order Traversal\n";
        cout << "3. Pre-Order Traversal\n";
        cout << "4. Post-Order Traversal\n";
        cout << "5. Delete an item\n";
        cout << "6. Run Task 5 Automatic Tests\n";
        cout << "7. Exit\n";
        cout << "Enter your choice (1-7): ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter value to insert: ";
            cin >> value;
            tree.insertValue(value);
            cout << "Value inserted successfully.\n";
            break;

        case 2:
            cout << "In-Order Traversal: ";
            tree.inorderTraversal();
            break;

        case 3:
            cout << "Pre-Order Traversal: ";
            tree.preorderTraversal();
            break;

        case 4:
            cout << "Post-Order Traversal: ";
            tree.postorderTraversal();
            break;

        case 5:
            cout << "Enter value to delete: ";
            cin >> value;
            tree.deleteValue(value);
            cout << "Deletion complete (if value existed).\n";
            break;

        case 6:
            testBST();   // Task 5 automatic testing
            break;

        case 7:
            cout << "Exiting program...\n";
            break;

        default:
            cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 7);

}
