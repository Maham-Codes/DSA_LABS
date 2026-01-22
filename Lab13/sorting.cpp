#include <bits/stdc++.h>
using namespace std;

// bubble sort
void bubble_sort(vector<int> &a){
    for(int i=0;i<a.size()-1;i++){
        for(int j=0;j<a.size()-1-i;j++){
            if(a[j] > a[j+1]){
                int temp=a[j];
                a[j]=a[j+1];
                a[j+1]=temp;
            }
        }
    }
}

// selection sort
void selection_sort(vector<int> &a){
    for(int i=0;i<a.size()-1;i++){
        int min_i = i;
        for(int j=i+1;j<a.size();j++){
            if(a[j] < a[min_i]) min_i=j;
        }
        swap(a[i], a[min_i]);
    }
}

// insertion sort
void insertion_sort(vector<int> &a){
    for(int i=1;i<a.size();i++){
        int key=a[i];
        int j=i-1;
        while(j>=0 && a[j]>key){
            a[j+1]=a[j];
            j--;
        }
        a[j+1]=key;
    }
}

// merge function
void mergee(vector<int> &a,int l,int m,int r){
    int n1=m-l+1, n2=r-m;
    vector<int> L(n1),R(n2);

    for(int i=0;i<n1;i++) L[i]=a[l+i];
    for(int i=0;i<n2;i++) R[i]=a[m+1+i];

    int i=0,j=0,k=l;
    while(i<n1 && j<n2){
        if(L[i]<=R[j]) a[k++]=L[i++];
        else a[k++]=R[j++];
    }
    while(i<n1) a[k++]=L[i++];
    while(j<n2) a[k++]=R[j++];
}

// merge sort
void merge_sort(vector<int> &a,int l,int r){
    if(l>=r) return;
    int m=(l+r)/2;
    merge_sort(a,l,m);
    merge_sort(a,m+1,r);
    mergee(a,l,m,r);
}

// helper to measure time
long long measure(void(*sortFunc)(vector<int>&), vector<int> arr){
    auto start = chrono::high_resolution_clock::now();
    sortFunc(arr);
    auto end   = chrono::high_resolution_clock::now();
    long long dur = chrono::duration_cast<chrono::milliseconds>(end-start).count();
    return dur;
}

long long measureMerge(vector<int> arr){
    auto start = chrono::high_resolution_clock::now();
    merge_sort(arr,0,arr.size()-1);
    auto end   = chrono::high_resolution_clock::now();
    long long dur = chrono::duration_cast<chrono::milliseconds>(end-start).count();
    return dur;
}

// main 
int main(){
    srand(time(0));

    cout<<"\ntask 1\n";
    
    vector<int> test = {5,3,1,4,2};

    cout<<"original array: ";
    for(int x:test) cout<<x<<" ";
    cout<<"\n";

    vector<int> t1=test;
    bubble_sort(t1);
    cout<<"bubble sorted: ";
    for(int x:t1) cout<<x<<" ";
    cout<<"\n";

    vector<int> t2=test;
    selection_sort(t2);
    cout<<"selection sorted: ";
    for(int x:t2) cout<<x<<" ";
    cout<<"\n";

    vector<int> t3=test;
    insertion_sort(t3);
    cout<<"insertion sorted: ";
    for(int x:t3) cout<<x<<" ";
    cout<<"\n";

    vector<int> t4=test;
    merge_sort(t4,0,t4.size()-1);
    cout<<"merge sorted: ";
    for(int x:t4) cout<<x<<" ";
    cout<<"\n";

    cout<<"\ntask 2 (average case timings)\n";

    vector<int> sizes = {10000,20000,50000};

    for(int n : sizes){
        cout<<"\narray size: "<<n<<"\n";
        vector<int> a(n);
        for(int i=0;i<n;i++) a[i]=rand()%100000;

        vector<int> b=a,c=a,d=a;

        long long tb = measure(bubble_sort,b);
        long long ts = measure(selection_sort,c);
        long long ti = measure(insertion_sort,d);
        long long tm = measureMerge(a);

        cout<<"bubble sort: "<<tb<<" ms\n";
        cout<<"selection sort: "<<ts<<" ms\n";
        cout<<"insertion sort: "<<ti<<" ms\n";
        cout<<"merge sort: "<<tm<<" ms\n";

        //show order from fastest to slowest
        vector<pair<long long,string>> rank = {
            {tb,"bubble"},
            {ts,"selection"},
            {ti,"insertion"},
            {tm,"merge"}
        };

        sort(rank.begin(),rank.end());

        cout<<"(fastest -> slowest): ";
        for(auto &p:rank){
            cout<<p.second<<" ("<<p.first<<" ms)  ";
        }
        cout<<"\n";
    }

    cout<<"\ntask 3 (best & worst using std::sort) \n";

    vector<int> a(20000);
    for(int i=0;i<20000;i++) a[i]=rand()%100000;

    cout<<"\noriginal array first 10 numbers: ";
    for(int i=0;i<10;i++) cout<<a[i]<<" ";
    cout<<"...\n";

    //best case
    sort(a.begin(),a.end());
    vector<int> b=a,c=a,d=a;

    cout<<"\nbest case (ascending sorted input):\n";
    cout<<"bubble = "<<measure(bubble_sort,b)<<" ms\n";
    cout<<"selection = "<<measure(selection_sort,c)<<" ms\n";
    cout<<"insertion = "<<measure(insertion_sort,d)<<" ms\n";
    cout<<"merge = "<<measureMerge(a)<<" ms\n";

    //worst case
    sort(a.begin(),a.end(),greater<int>());
    b=a; c=a; d=a;

    cout<<"\nworst case (descending sorted input):\n";
    cout<<"bubble = "<<measure(bubble_sort,b)<<" ms\n";
    cout<<"selection = "<<measure(selection_sort,c)<<" ms\n";
    cout<<"insertion = "<<measure(insertion_sort,d)<<" ms\n";
    cout<<"merge = "<<measureMerge(a)<<" ms\n";
    
    system("pause");
    return 0;
}
