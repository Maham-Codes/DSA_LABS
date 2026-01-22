#include<iostream>
using namespace std;

int main(){
    int n;
    cout<<"Enter the number of elements: ";
    cin>>n;
    int *arr = new int[n];
 cout<<"Array of elements: "<<endl;
    for(int i=0;i<n;i++){
        arr[i] = i+1;
        cout<<arr[i]<<" ";
    }
    cout<<endl;
    delete[] arr;

    system("pause");
    return 0;
}