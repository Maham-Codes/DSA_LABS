#include<iostream>
using namespace std;

int main(){
    int n;
    cout<<"Enter the number of elements: ";
    cin>>n;
    int *arr = new int[n];
    cout<<"Enter "<<n<<" elements: ";
    for(int i=0;i<n;i++){
        cin>>arr[i];
    }
   int sum =0;
    for(int i=0;i<n;i++){
       sum+=arr[i];
    }
    cout<<"Sum of elements: "<<sum<<endl;
    delete[] arr;

    system("pause");
    return 0;
}