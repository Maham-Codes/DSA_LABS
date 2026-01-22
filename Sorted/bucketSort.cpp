#include<iostream>
#include<vector>
#include<algorithm>

using namespace std;

void bucket(vector<int> &arr){
    int bucketCount = arr.size();
    int maxVal = *max_element(arr.begin(), arr.end());
    int minVal = *min_element(arr.begin(), arr.end());

    vector<vector<int>> buckets(bucketCount);

    for(int i=0; i<bucketCount; i++){
       int idx = (bucketCount * (arr[i] - minVal)) / (maxVal - minVal + 1);
       buckets[idx].push_back(arr[i]);

    }
    int index=0;
    for (int i = 0; i < bucketCount; i++) {
        sort(buckets[i].begin(), buckets[i].end());
        for (int x : buckets[i]) {
            arr[index++] = x;
        }
    }

}

int main(){
    vector<int> arr = {7,3,9,2,5};
    cout<<"Original"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }

    bucket(arr);

    cout<<"\nSorted"<<endl;
    for (int x : arr) {
    cout << x << " ";
    }
    cout<<endl;
    system("pause");
    return 0;
}
