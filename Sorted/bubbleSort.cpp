#include<iostream>
#include<vector>

using namespace std;

void bubble(vector<int> &arr){
    for(int i=0; i<arr.size()-1; i++){
        for(int j=0; j<arr.size()-1-i; j++){
           if(arr[j] > arr[j+1])
           swap(arr[j],arr[j+1]);
    }
    }
}


int main(){
    vector<int> arr = {7,3,9,2,5};
    cout<<"Original"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }

    bubble(arr);

    cout<<"\nSorted"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }
    cout<<endl;
    system("pause");
    return 0;
}
