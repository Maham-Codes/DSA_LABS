#include<iostream>
#include<vector>
#include<algorithm>
using namespace std;

//bubble
void bubble(vector<int> &arr){
    for(int i=0;i<arr.size()-1;i++){
        for(int j=0;j<arr.size()-1-i; j++){
            if(arr[j]<arr[j+1]){
                swap(arr[j],arr[j+1]);
            }
        }
    }
}

//bucket
void bucket(vector<int> &arr){
    int bcount = arr.size();
    int max = *max_element(arr.begin(),arr.end());
    int min = *min_element(arr.begin(),arr.end());

    vector<vector<int>>buckets(bcount);

    for(int i=0;i<bcount;i++){
        int idx = (bcount *(arr[i]-min))/(max-min+1);
        buckets[idx].push_back(arr[i]);
    }
    int index=0;
    for(int i=0; i<bcount; i++){
        sort(buckets[i].begin(),buckets[i].end());
         for(int b: buckets[i]){
             arr[index++] = b;
    }
    }   
}

//count
void countSort(vector<int> arr){
    
    int max = *max_element(arr.begin(),arr.end());
    vector<int> counted(max+1,0);

    for(int i=0; i<arr.size(); i++){
        counted[arr[i]]++;
    }

    int index=0;
    for(int i=0; i<=max;i++){
        while(counted[i]>0){
         arr[index++]= i;
         counted[i]--;
        }  
    }
}

//insertion
void insert(vector<int> arr){
        for(int i=0;i<arr.size();i++){
            for(int j=i+1; j<arr.size()-i-1;j++){
                if(arr[j]>arr[j+1]){
                    swap(arr[j],arr[j+1]);
                }
                else
                break;
            }
        }
}


//