#include <iostream>
#include <vector>
using namespace std;

class Node {
public:
    int data;
    Node* next;
    Node(int d) {
        data = d;
        next = NULL;
    }
};

class LinkedList {
public:
    Node* head;
    LinkedList() { head = NULL; }

    void insertEnd(int val) {
        Node* n = new Node(val);
        if (head == NULL) {
            head = n;
            return;
        }
        Node* t = head;
        while (t->next != NULL) t = t->next;
        t->next = n;
    }
};

// Spiral Matrix
void spiralMatrix(Node* head, int m, int n) {
     vector<vector<int>> mat(m, vector<int> (n,-1));
     int top=0, left=0, bottom = m-1, right = n-1;
     Node *curr = head;

     while(top<=bottom && left<=right && curr !=NULL){

    for(int i=left; i<=right && curr!= NULL; i++){
            mat[top][i] = curr->data;
            curr = curr->next;
     }
     top++;
    for(int i=top; i<=bottom && curr!= NULL; i++){
            mat[i][right] = curr->data;
            curr = curr->next;
     }
     right--;
    for(int i=right; i>=left && curr!= NULL; i--){
            mat[bottom][i] = curr->data;
            curr = curr->next;
     }
     bottom--;
    for(int i=bottom; i>=top && curr!= NULL; i--){
            mat[i][left] = curr->data;
            curr = curr->next;
     }
     left++;

      }
      for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++)
            cout << mat[i][j] << "   ";
        cout << endl;
    }
}

int main() {
    LinkedList list;

    for (int i = 1; i <= 9; i++)
        list.insertEnd(i);
  
   
    cout << "Spiral Matrix (3x3):" << endl;
    spiralMatrix(list.head, 3, 3);
    cout<<endl;

    cout << "Spiral Matrix (3x4):" << endl;
    spiralMatrix(list.head, 3, 4);
    cout<<endl;

    system("Pause");
    return 0;
}