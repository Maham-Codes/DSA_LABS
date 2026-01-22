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


void ZigZag(){
    if(head == NULL) return;

    Node *t = head;
    bool flag = true; //true for less than < , false for greater thaN >
    while(t->next != NULL){
        if(flag){ //should be less than otherwise swp
            if(t->data > t->next->data)
              swap(t->data, t->next->data);
        }
        else{ //should be graeter than otherwise swp
             if(t->data < t->next->data)
              swap(t->data, t->next->data);
        }
        flag = !flag;
        t = t->next;
    }
}

};

int main() {
    linkedList list;

    list.insertAtHead(1);
    list.insertAtHead(2);
    list.insertAtHead(6);
    list.insertAtHead(8);
    list.insertAtHead(7);
    list.insertAtHead(3);
    list.insertAtHead(4);

    cout << "Original List: ";
    list.displayList();

    list.ZigZag();

    cout << "Zigzag List:   ";
    list.displayList();

    system("Pause");
    return 0;
}