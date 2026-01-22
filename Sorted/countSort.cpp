#include<iostream>
#include<vector>
using namespace std;

void countSort(vector<int> &arr) {
    int n = arr.size();

    // Step 1: Find maximum element
    int maxVal = arr[0];
    for(int i = 1; i < n; i++) {
        if(arr[i] > maxVal)
            maxVal = arr[i];
    }

    // Step 2: Create count array
    //count tells no of occurences
    vector<int> count(maxVal + 1, 0);

    // Step 3: Store frequency
   //cummulative freq tells position of occurences
    for(int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    // Step 4: Rebuild sorted array
    int index = 0;
    for(int i = 0; i <= maxVal; i++) {
        while(count[i] > 0) {
            arr[index++] = i;
            count[i]--;
        }
    }
}

int main() {
    vector<int> arr = {7, 3, 9, 2, 5};

    cout << "Original\n";
    for(int x : arr) cout << x << " ";

    countSort(arr);

    cout << "\nSorted\n";
    for(int x : arr) cout << x << " ";

    system("pause");
    return 0;
}
