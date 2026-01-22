#include<iostream>
using namespace std;

class ArrayList{
    public:
    static const int MaxSize = 10;
    int length = 0;
    int array[MaxSize];

    bool isEmpty(){
        return length ==0;
    }

     bool isFull(){
        return length == MaxSize;
    }

    void insertAtEnd(int value){
        if(!isFull()){
            array[length++] = value;
        }
        else
        cout<<"List is full. No space."<<endl;
    }

    void makeRoom(int pos){
        for(int i=length-1; i>=pos; i--){
            array[i+1] = array[i];
        }
    }

    void insertAtPosition(int pos, int value){

      if (pos < 0 || pos > length || isFull()) {
    cout << "Invalid position or list is full.\n";
    return;
}
        makeRoom(pos);
        array[pos] = value;
        length++;
       
    }

    int search(int value){
       for(int i=0; i< length; i++){
        if(array[i] == value)
        return i;
       }
       return -1;
    }

    void fillRoom(int index){
        for(int i=index; i< length-1; i++){
            array[i] = array[i+1];
        }
    }

    void Delete(int value){
        int index = search(value);
        if(index != -1){
            fillRoom(index);
            length--;
        }
        else{
            cout<<"Value not found. cannot delete.";
        }
    }

    void printList(){
         if (isEmpty()) {
            cout << "List is empty.\n";
            return;
        }
        for(int i=0; i< length; i++){
            cout<<array[i]<<" ";
        }
        cout<<endl;
    }
};
int main() {
    ArrayList list;
    list.insertAtEnd(10);
    list.insertAtEnd(20);
    list.insertAtPosition(15, 1);
    list.printList();          // Output: 10 15 20
    list.Delete(15);
    list.printList();          // Output: 10 20
    cout << "Is list full? " << list.isFull() << endl;
    cout << "Is list empty? " << list.isEmpty() << endl;
    return 0;
}



// #include <iostream>
// using namespace std;

// class ArrayList {
// public:
//     static const int MaxSize = 8;
//     int length = 0;
//     int array[MaxSize];

//     bool isEmpty() {
//         return length == 0;
//     }

//     bool isFull() {
//         return length == MaxSize;
//     }

//     void InsertAtEnd(int value) {
//         if (!isFull()) {
//             array[length++] = value;
//         } else {
//             cout << "List is full. Cannot insert.\n";
//         }
//     }

//     void MakeRoom(int position) {
//         // Shift elements to the right from position to end
//         for (int i = length - 1; i >= position; i--) {
//             array[i + 1] = array[i];
//         }
//     }

//     void InsertAtPosition(int value, int position) { 
//         if (!isFull() && position >= 0 && position <= length) {
//             MakeRoom(position);
//             array[position] = value;
//             length++;
//         } else {
//             cout << "Invalid position or list is full.\n";
//         }
//     }

//     int Search(int value) {
//         for (int i = 0; i < length; i++) {
//             if (array[i] == value)
//                 return i;
//         }
//         return -1; // Not found
//     }

//     void FillRoom(int index) {
//         // Shift elements to the left starting from index
//         for (int i = index; i < length - 1; i++) {
//             array[i] = array[i + 1];
//         }
//     }

//     void Delete(int value) {
//         int index = Search(value);
//         if (index != -1) {
//             FillRoom(index);
//             length--;
//         } else {
//             cout << "Value not found. Cannot delete.\n";
//         }
//     }

//     void PrintList() {
//         if (isEmpty()) {
//             cout << "List is empty.\n";
//             return;
//         }
//         for (int i = 0; i < length; i++) {
//             cout << array[i] << " ";
//         }
//         cout << endl;
//     }
// };

// int main() {
//     ArrayList list;
//     list.InsertAtEnd(10);
//     list.InsertAtEnd(20);
//     list.InsertAtPosition(15, 1);
//     list.PrintList();          // Output: 10 15 20
//     list.Delete(15);
//     list.PrintList();          // Output: 10 20
//     cout << "Is list full? " << list.isFull() << endl;
//     cout << "Is list empty? " << list.isEmpty() << endl;
//     return 0;
// }