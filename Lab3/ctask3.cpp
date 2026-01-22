#include<iostream>
using namespace std;

//class of node
class Node {
	public:
	int data;
	Node *next;
	Node(){
		data = 0;
        next = NULL;
	}
	Node(int data){
		this -> data = data ;
        this -> next = NULL;
	}
};

class linkedList{
	Node *head;
	public:

	linkedList(){
		head = NULL;
	}

	void insertAtHead(int new_value){

		Node *newNode = new Node (new_value);
          if(head == NULL){
			head = newNode;
			return;
		  }
        newNode-> next = head;
		head = newNode;
	}

    void insertAtLocation(int location,int new_value){
		  if (location <= 0) {
            cout << "Invalid location!" << endl;
            return;
        }
		Node *newNode = new Node (new_value); 

		if(location == 1){
			insertAtHead(new_value);
			return;
		}
        Node *temp = head;
		for(int i=1; temp!= NULL && i<location - 1; i++){
			temp = temp->next;
		}

         if (temp == NULL) {
        cout << "Location out of bounds!" << endl;
        delete newNode; // prevent leak
        return;
        }

        newNode -> next = temp -> next;
        temp-> next = newNode;
	}

    void deleteVal(int val){
        if(head == NULL)
        cout<<"Empty list.";

        if(head->data == val){
            Node *temp = head;
            temp = temp->next;
            delete temp;
            return;
        }

        Node *prev = head;
        Node *curr = head->next;
		while(curr !=NULL && curr->data != val){
			prev = curr;
            curr = curr->next;
		}
		if(curr == NULL) cout<<"Element not found.";

		prev -> next = curr -> next;
		delete curr;
    }
    void displayList(){
		if(head ==NULL){
			cout<<"EMpty List!";
		    return;
		}
		cout<<"LIST: ";
		Node *temp = head;
		while(temp != NULL){
              cout<<temp->data<<" ";
			  temp = temp-> next;
		}
		cout<<endl;
	}

    void countList(){
		if(head ==NULL){
			cout<<"EMpty List!";
		    return;
		}
		int count = 0;
		Node *temp = head;
		while(temp != NULL){
			  count++;
			  temp = temp-> next;
		}
		cout<<"List contains "<<count<<" nodes."<<endl;
	}


	bool isPalindrome(){
    if(head == NULL || head->next == NULL) return true;
    
	int arr[50];
	int i=0;
	Node *t = head;
	while(t!=NULL){
		arr[i++] = t->data;
        t = t->next;
	}
	int l =0;
	int r=i-1;

	while(l<r){
		if(arr[l] != arr[r]) return false;
		l++;
		r--;
	}
  return true;
}

};