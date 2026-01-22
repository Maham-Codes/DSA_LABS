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
            head = head->next; //mistake corrected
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


int main() {
    linkedList list1;
    list1.insertAtHead(10);
    list1.insertAtHead(20);
    list1.insertAtHead(30);
    list1.insertAtHead(20);
    list1.insertAtHead(10);

    cout << "List 1: ";
    list1.displayList();
    cout << (list1.isPalindrome() ? "Palindrome" : "Not Palindrome")<<endl;

    linkedList list2;
    list2.insertAtHead(1);
    list2.insertAtHead(2);
    list2.insertAtHead(3);

    cout << "\nList 2: ";
    list2.displayList();
    cout << (list2.isPalindrome() ? "Palindrome" : "Not Palindrome")<<endl;

	system("Pause");

    return 0;
}
    // int main(){
	// 	linkedList list;
    //     list.insertAtHead(1);
	// 	list.insertAtHead(3);
	// 	list.insertAtHead(4);
	// 	list.insertAtLocation(3, 2);
	// 	list.insertAtHead(5);
	// 	list.displayList();
	// 	list.countList();	

	// 	list.deleteVal(3);
	// 	cout<<"After deletion: "<<endl;
	// 	list.displayList();
	// 	list.countList();	
		
	// 	system("Pause");
	// }

