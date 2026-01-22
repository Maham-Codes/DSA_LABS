#include<iostream>
#include<vector>
#include <algorithm>

using namespace std;


void countSortForRadix(vector<int> &arr, int exp){
    int n= arr.size();
    vector<int> output(n);
    int count[10] = {0};

    //After cumulative count, this is the key meaning:
    //count[d] = number of elements whose digit is ≤ d
    //Not an index. A quantity (count).

    // Step 1: Count digit occurrences
    for(int i=0; i < n ; i++){
        count[(arr[i]/ exp)% 10]++;
    }
     cout<<"\n\nCount array for "<<exp<<": ";
    for (int x : count) {
    cout << x << " ";
    }
    //count[d] tells where the block of numbers with digit d ends in the output array.
    //Cumulative count shows the ending index for each digit in the sorted output,
    // which helps place elements in their correct positions.

    //Why can a COUNT tell us a POSITION?
    //Because array positions are just counts starting from 0.

    // Step 2: Cumulative count
    //We start from 1 because cumulative sum always depends on the previous index,
    // and we stop at 9 because digits range from 0 to 9.
    for(int i=1; i<10 ; i++){
        count[i] += count[i-1];
    }
   cout<<"\n\nUpdatedCount array for "<<exp<<": ";
    for (int x : count) {
    cout << x << " ";
    }

    // Step 3: Build output array (stable)
    for(int i= n-1; i>=0; i--){
        int digit = (arr[i]/ exp)% 10;
        output[count[digit] - 1] = arr[i];
        count[digit]--;    
    }
    
    // Step 4: Copy back to original array
    //changing actual array for output
    for(int i=0;i<n;i++){
        arr[i] = output[i];
    }

}


void radix(vector<int> &arr){
    //max_element() returns an iterator, not the value so we dereference it using *
    int maxVal = *max_element(arr.begin(), arr.end());

    //do count sort for every digit place starting from ones, tens, hundreds
    //exponent = exp
    //when 471/1000 = 0 loop stops when maxVal/exp becomes 0
    for(int exp=1; maxVal/exp > 0; exp*=10){
         countSortForRadix(arr, exp);
    }

}

int main(){
    vector<int> arr = {17,113,11,12,5};
    cout<<"Original"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }

    radix(arr);

    cout<<"\nSorted"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }
    cout<<endl;
    system("pause");
    return 0;
}




