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
};
    int main(){
		linkedList list;
        list.insertAtHead(1);
		list.insertAtHead(3);
		list.insertAtHead(4);
		list.insertAtLocation(3, 2);
		list.displayList();
		list.countList();	
		system("Pause");
	}

