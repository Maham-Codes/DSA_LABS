#include<iostream>
using namespace std;

int main(){
    int *ptr = new int;
    *ptr = 5;
    cout<<"Dynamically allocated integer: "<<*ptr<<endl;
    
    delete ptr;
    ptr = nullptr;  
    system("pause");
    return 0;
}