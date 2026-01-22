#include<iostream>
using namespace std;

int main(){
    int *ptr = new int(5);
    cout<<"Before deletion: "<<*ptr<<endl;
    delete ptr;
     cout<<"After deletion undefined behavior: "<<*ptr<<endl;

    ptr = nullptr;

    system("pause");
    return 0;
}