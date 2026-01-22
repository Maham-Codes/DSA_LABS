#include<iostream>
#include<vector>

using namespace std;
int getMaxIndex(vector<int> &arr, int start, int end){
    int max = start;
    for(int i=start; i<=end; i++){  //include last index
      if(arr[max]<arr[i])
      max = i;
    }
    return max;
}

void selection(vector<int> &arr){

     for(int i=0; i<arr.size(); i++){
         //find max element and swap it in its correct position
         int last = arr.size() - 1 - i;
         int max = getMaxIndex(arr, 0, last);
         swap(arr[last], arr[max]);
     }

}

int main(){
    vector<int> arr = {7,3,9,2,5};
    cout<<"Original"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }

    selection(arr);

    cout<<"\nSorted"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }
    cout<<endl;
    system("pause");
    return 0;
}
