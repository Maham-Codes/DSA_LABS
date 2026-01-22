#include<iostream>
#include<vector>

using namespace std;

//low high for knowing what part of array we are at
//s and e for swapping
void quick(vector<int> &arr, int low, int high){
         if(low>=high)
         return;
    int s = low;
    int e = high;
    int m = s + (e-s)/2;
    int pivot = arr[m];
         while(s<=e){
            while(arr[s]<pivot){
                s++;
            }
             while(arr[e] > pivot){
                e--;
            }
            //a reason why it does not recheck when rest of the array is sorted
            //because we use loop check again
            if(s<=e){
                swap(arr[s],arr[e]);
                s++; 
                e--;
            }
            //now pivot is at correct condition
         }
         quick(arr, low, e);
         quick(arr, s, high);
    
}

int main(){
    vector<int> arr = {7,3,9,2,5};
    cout<<"Original"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }

    quick(arr, 0, arr.size()-1);

    cout<<"\nSorted"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }
    cout<<endl;
    system("pause");
    return 0;
}
