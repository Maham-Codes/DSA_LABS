#include<iostream>
#include<vector>

using namespace std;

void insertion(vector<int> &arr){
    for(int i=0; i<arr.size()-1; i++){
        for(int j=i+1; j>0; j--){
           if(arr[j] < arr[j-1]){
             swap(arr[j],arr[j-1]);
           }
           else  {
              break;
           }    
    }
    }
}

int main(){
    vector<int> arr = {7,3,9,2,5};
    cout<<"Original"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }

    insertion(arr);

    cout<<"\nSorted"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }
    cout<<endl;
    system("pause");
    return 0;
}
