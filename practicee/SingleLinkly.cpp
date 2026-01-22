#include<iostream>
#include<vector>
using namespace std;

class Node{
    public:
      int data;
      Node *next;
      Node(){
        data = 0;
        next = NULL;
      }
      Node(int data){
        this -> data = data;
        this -> next = NULL;
      }
};
class LinkedList{
    public:
    Node *head;
    LinkedList(){
        head = NULL;
    }
    void insertAtHead(int data){
        Node *newNode = new Node(data);
         if(head == NULL){
            head = newNode;
            return;
         }
         newNode -> next = head;
         head = newNode;
    }

    void insertAtEnd(int data){
        Node *newNode = new Node(data);
         if(head == NULL){
            head = newNode;
            return;
         }
         Node *temp = head;
         while(temp->next != NULL){
           temp = temp->next;
         }
         temp->next = newNode;
         
    }

    void insertAtLoc(int data, int loc){
           if(loc<=0){
            cout<<"Invalid location";
            return;
           }
           Node *newNode = new Node(data);
           if(loc == 1){
            insertAtHead(data);
            return;
           }
           Node *temp = head;
           for(int i=1; temp!=NULL && i<loc-1; i++){
                temp = temp->next;
           }
           if(temp == NULL){
            cout<<"Location out of bounds.";
            delete newNode;
            return;
           }
           newNode -> next = temp -> next;
           temp -> next = newNode;
    }
    void deleteByVal(int data){
        if(head == NULL){
            cout<<"EMpty ist";
            return;
        }
        
        if(head -> data == data){
            Node *temp = head;
            head = head -> next;
            delete temp;
            return;
        }
        Node *prev;
        Node *curr = head;  
        
       while(curr !=NULL && curr->data != data){
        prev = curr;
        curr  = curr -> next;    
        }
        if(curr == NULL) cout<<"Element not found"<<endl;
        prev -> next = curr -> next;
        delete curr;
    }
    void displayList(){
        Node *temp = head;
        for(int i=0 ;  temp !=NULL; i++){
            cout<<temp -> data<<" -> ";
            temp = temp ->next;
        }
        cout<<" NULL "<<endl;
    }
    void numOfNodes(){
        Node *temp = head;
        int count = 0;
        for(int i=0 ;  temp !=NULL; i++){
            count++;
            temp = temp ->next;
        }
        cout<<"Number of nodes in list = "<<count<<endl;
    }

    bool isPalindrome(){
        int arr[50];
        int i=0;
        Node *n = head;
        while(n != NULL){
            arr[i++] = n->data;
            n= n->next;
        }
        int l=0;
        int r=i-1;
        while(l<r){
            if(arr[l] != arr[r])
            return false;
            l++;
            r--;
        }   
        return true;
     }
     
void zigzag(){
    if(head == NULL) return;
    Node *temp = head;
    bool flag = true;
    //flag true for <, false for >
    while(temp->next != NULL){
        if(flag){
            if(temp->data > temp->next->data){
                swap(temp->data , temp->next->data);
            }
        }
        else{
            if(temp->data < temp->next->data){
                swap(temp->data , temp->next->data);
            }
        }
        flag = !flag;
        temp = temp->next;
    } 
}

void spiralMatrix(int row, int col, Node *head){
    vector<vector<int>> mat(row, vector<int> (col,-1));
    int top =0, bottom = row-1, left=0, right=col-1;
    Node *curr=head;
    while(top<=bottom && left<=right){
        for(int i=left; i<=right && curr!=NULL ; i++){
            mat[top][i] = curr->data;
            curr = curr -> next; 
        }
        top++;
        for(int i=top; i<=bottom && curr!=NULL; i++){
            mat[i][right] = curr->data;
            curr = curr -> next; 
        }
        right--;
        for(int i=right; i>=left && curr!=NULL; i--){
            mat[bottom][i] = curr->data;
            curr = curr -> next; 
        }
        bottom--;
        for(int i=bottom; i>=top && curr!=NULL; i--){
            mat[i][left] = curr->data;
            curr = curr -> next; 
        }
        left++;
    }
    for(int i=0;i<row;i++){
        for(int j=0;j<col;j++){
            cout<< mat[i][j]<<" ";
        }
        cout<<endl;
    }
}

   void alternateNodes(){
    Node *temp = head;
    while(temp->next != NULL){
        temp->next =  temp->next->next;
        temp =  temp->next;
    }      
    }

    void reverseList(){
        Node *temp = head;
    }

};

int main(){
      //LinkedList linky;
    // linky.insertAtHead(10);
    // linky.insertAtHead(8);
    // linky.insertAtHead(4);
    // linky.insertAtHead(2);

    // linky.insertAtLoc(6,3);

    // linky.displayList();

    // linky.numOfNodes();

    // linky.deleteByVal(6);

    // linky.displayList();                        

    // linky.numOfNodes();

    // linky.insertAtEnd(1);
    // linky.insertAtEnd(2);
    // linky.insertAtEnd(3);
    // linky.insertAtEnd(3);
    // linky.insertAtEnd(2);
    // linky.insertAtEnd(1);
    // linky.displayList();
    // cout<<"List ";
    // cout<< (linky.isPalindrome() ? "Palindrome": "Not a Palindrome")<<endl;

    // LinkedList list;
    // list.insertAtHead(1);
    // list.insertAtHead(2);
    // list.insertAtHead(6);
    // list.insertAtHead(8);
    // list.insertAtHead(7);
    // list.insertAtHead(3);
    // list.insertAtHead(4);

    // cout << "Original List: ";
    // list.displayList();

    // list.zigzag();

    // cout << "Zigzag List:   ";
    // list.displayList();

    LinkedList linky;
      for (int i = 1; i <= 9; i++)
        linky.insertAtEnd(i);

        linky.displayList();
    //  cout<<"Spiral matrix: "<<endl;
    //  linky.spiralMatrix(3,3,linky.head);

     cout<<"Alternate nodes:"<<endl;
     linky.alternateNodes();
     linky.displayList();
    system("Pause");
    return 0;
    
}
