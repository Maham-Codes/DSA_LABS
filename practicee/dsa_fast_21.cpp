/*
An interval is an ordered pair of (si,fi) where si represents starting time and
fi represents final time of an interval i. You are given an instance ItervalArray 
of DynamicSafeArray<Interval> type.  You need to perform the following two tasks: 
a. You need to produce an integer array for representing ith smallest interval at the 
ith position. The SortedIntervals is also an instance of DynamicSafeArray<int>.  
b. You need to produce another integer array for representing number of conflicts 
intervals (any pair of intervals if overlapping) for each sorted interval call it 
NoOfConflictsInSortedIntervals  For example, if the following array of intervals 
given to you, the required two arrays would contain the content given below:  
IntervalArray = {(2,4), (5,9), (10,12), (3,9), (7,11)}  
SortedInterval = {0, 2, 1, 4, 3}  
NoOfConflictInSortedIntervals ={ 1, 1, 2, 3, 3}    

*/
#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

// ------------------------
// mock DSA wrapper
// ------------------------
template <class T>
class DSA {
    vector<T> v;
public:
    DSA() {}
    DSA(int n) { v.resize(n); }

    int length() { return v.size(); }

    T& operator[](int i) { return v[i]; }
    const T& operator[](int i) const { return v[i]; }

    void push(T x) { v.push_back(x); }
};

// Add DynamicSafeArray alias
template <class T>
using DynamicSafeArray = DSA<T>;

// ------------------------
// interval structure
// ------------------------
struct interval {
    int first;   // start
    int second;  // finish
    int index;   // original index
};



// ------------------------
// sort by finishing time
// ------------------------
DSA<interval> sort(DSA<interval> arr)
{
    for(int i=0; i<arr.length()-1 ; i++)
    {
        for(int j=0 ; j<arr.length()-1 ; j++)
        {
            if(arr[j].second > arr[j+1].second)
                swap(arr[j], arr[j+1]);
        }
    }
    return arr;
}



// ------------------------
// get sorted indices
// ------------------------
DSA<int> getIndexSort(DSA<interval> arr)
{
    DSA<interval> sorted = sort(arr);
    DSA<int> indexes(sorted.length());

    for(int i=0;i<sorted.length();i++)
    {
        indexes[i] = sorted[i].index; 
    }
    return indexes;
}



// ------------------------
// count conflicts
// ------------------------
DSA<int> conflict(DSA<interval> arr)
{
    DSA<interval> sorted = sort(arr);
    DSA<int> conflicts(arr.length());

    for(int i=0;i<sorted.length();i++)
    {
        int c = 0;

        for(int j=0;j<sorted.length();j++)
        {
            if(i==j) continue;

            if(sorted[i].first < sorted[j].second &&
               sorted[j].first < sorted[i].second)
            {
                c++;
            }
        }

        conflicts[i] = c;
    }

    return conflicts;
}




// ------------------------
// DRIVER MAIN
// ------------------------
int main() {

    DSA<interval> arr;

    // Example:  {(2,4), (5,9), (10,12), (3,9), (7,11)}
    interval a = {2,4,0};
    interval b = {5,9,1};
    interval c = {10,12,2};
    interval d = {3,9,3};
    interval e = {7,11,4};

    arr.push(a);
    arr.push(b);
    arr.push(c);
    arr.push(d);
    arr.push(e);

    cout << "Sorted indices based on finish time:\n";
    DSA<int> sortedIndexes = getIndexSort(arr);

    for(int i=0;i<sortedIndexes.length();i++)
        cout << sortedIndexes[i] << " ";

    cout << "\n\nConflicts for sorted intervals:\n";
    DSA<int> conflictsArr = conflict(arr);

    for(int i=0;i<conflictsArr.length();i++)
        cout << conflictsArr[i] << " ";

    return 0;
}


/*
You are given two singly linked lists L1 and L2. Write a function to Delete from list L1, 
nodes whose positions are to be found in an ordered list L2 possible empty. For instance, 
if L1 = (A B C D E) and L2 = (2 4 8), then the second and the fourth nodes are to be deleted 
from list L1 (the eighth node does not exist), and after deletion, L1= (A C E). 
*/

struct ListNode {
    char data;
    ListNode* next;
};

ListNode* deletePositions(ListNode* L1, ListNode* L2)
{
    if (!L1) return nullptr;

    ListNode* curr1 = L1;
    ListNode* prev1 = nullptr;
    ListNode* curr2 = L2;

    int pos = 1;

    while (curr1 && curr2)
    {
        if (pos == curr2->data)   // data in L2 stores position
        {
            // delete current node from L1
            if (prev1 == nullptr)
                L1 = curr1->next;
            else
                prev1->next = curr1->next;

            ListNode* del = curr1;
            curr1 = curr1->next;
            delete del;

            curr2 = curr2->next;     // move to next position in L2
        }
        else
        {
            prev1 = curr1;
            curr1 = curr1->next;
        }

        pos++;
    }

    return L1;
}


/*
One FASTIAN suggested a very crafty implementation of combined Stack and Queue in an array. He used a DynamicSafeArray suggested during the course to use for it. He called it StackQ. The idea is to keep a queue (FIFO) from the right side of the array, while a stack (LIFO) from the left side of the array. The class implementation for this StackQ is having three indexes, one for top of the stack and two for both front and rear of the queue.  The following diagram represents one instance of this data structures at some point in time
*/
template<typename T>
class StackQ{
private:
    DynamicSafeArray<T> *Data;
    int top;    
    int front;
    int rear;
    int size;

public:

    StackQ(int sz){
        size = sz;
        Data = new DynamicSafeArray<T>(size);
        top = -1;
        rear = size;  // queue rear begins at right end
        front = size; // empty queue
    }

    // ----- STACK ------

    bool IsFullStack(){
        return (top + 1 == rear);
    }

    bool IsEmptyStack(){
        return (top == -1);
    }

    void Push(T element){
        if(!IsFullStack()){
            top++;
            (*Data)[top] = element;
        }
    }

    void Pop(){
        if(!IsEmptyStack())
            top--;
    }

    T Peek(){
        if(!IsEmptyStack())
            return (*Data)[top];
    }


    // ----- QUEUE -----

    bool IsFullQueue(){
        return (rear - 1 == top);
    }

    bool IsEmptyQueue(){
        return (front == rear);
    }

    void Enqueue(T element){
        if(!IsFullQueue()){
            rear--;
            (*Data)[rear] = element;
        }
    }

    void Dequeue(){
        if(!IsEmptyQueue()){
            front--;
        }
    }

    T Process(){
        if(!IsEmptyQueue())
            return (*Data)[front - 1];
    }
};

/*
You are given a string  of all unique characters for  example  PAIR.  
You need to write a  recursive solution  to count all possible  DeArrange strings. 
A DeArrange string is a permutation of  original string such that no character appears 
on it original position in the string. For the given example AIRP is a DeArrange string.  
Clearly identify the base and recursive case. You need to follow the given signature as well.  
int DeArrangeString(int stringLength).
*/

//returning n = the total number of permutations of length n such that no character appears 
// in its original index.
int DeArrangeString(int n) {

    // base cases
    if(n == 1) return 0;
    if(n == 2) return 1;

    // recursive case
    return (n - 1) * (DeArrangeString(n - 1) + DeArrangeString(n - 2));
}

/*
Given an array A of n >= 10000 distinct positive integers. Write an algorithm that will output 
one element x of A such that x is not among the top 5 elements of A, neither is it among the bottom
5 elements of A. Note that the top and bottom 5 elements of A are the first 5 and the last 5 
elements when  A  is  sorted.  Your  algorithm  should  not  take  more  than  say  50  comparisons.
Only comparisons count! All other arithmetic/memory operations are free. [5] We can use Radix sort 
for this, as it is non-comparison sorting technique which uses extra space and arithmetic 
operations. Since, our arithmetic operations and memory are free Radix seems the best and 
only option. As in Count we will require the max (will take 10,000 comparisons). Using arithmetic, 
we can generate an index which will be in range between 5 – 9994
*/
#include <iostream>
#include <vector>
#include <cstdlib>
using namespace std;

// ---------------------------------------------------------------
//  Radix Sort (base-10, non-comparison)
// ---------------------------------------------------------------
void radixSort(vector<int>& arr)
{
    const int radix = 10;
    const int digits = 10; // Maximum digits for int32

    vector<vector<int>> buckets(radix);

    int factor = 1;

    for (int d = 0; d < digits; d++, factor *= radix)
    {
        // empty buckets
        for(int i=0;i<radix;i++)
            buckets[i].clear();

        // distribute numbers based on digit
        for(int x : arr)
            buckets[(x / factor) % radix].push_back(x);

        // collect back in order
        int k = 0;
        for(int i=0;i<radix;i++)
            for(int x : buckets[i])
                arr[k++] = x;
    }
}


// ---------------------------------------------------------------
// Pick a middle element, not in smallest 5 or largest 5
// ---------------------------------------------------------------
int pickNotExtreme(vector<int>& arr)
{
    radixSort(arr);     // no comparisons used

    int n = arr.size();

    // choose random index between 5 and n-6 inclusive
    int index = 5 + (rand() % (n - 10));

    return arr[index];
}



// ---------------------------------------------------------------
// Driver : Test example with N=10000
// ---------------------------------------------------------------
// int main()
// {
//     int n = 10000;
//     vector<int> A(n);

//     // fill array with random distinct values
//     for(int i=0;i<n;i++)
//         A[i] = rand() % 10000000 + i; // distinct guaranteed

//     int result = pickNotExtreme(A);

//     cout << "Valid returned element = " << result << endl;
// }


/*
 You are given a pair of Binary Trees with root pointers. Write a function that takes these 
 pointers as input and decide whether they are mirror image of each other’s or not. 
*/
struct TreeNode {
    int data;
    TreeNode* left;
    TreeNode* right;
};

bool areMirror(TreeNode* a, TreeNode* b)
{
    // Case 1: both subtrees empty → mirror
    if(a == nullptr && b == nullptr)
        return true;

    // Case 2: one empty, one not → not mirror
    if(a == nullptr || b == nullptr)
        return false;

    // Case 3: check data + mirror subtrees
    return (a->data == b->data) &&
           areMirror(a->left, b->right) &&
           areMirror(a->right, b->left);
}


//second largest in BST 
int secondLargest(TreeNode* root) {
    if (!root || (!root->left && !root->right))
        throw runtime_error("Tree must have at least 2 nodes");

    TreeNode* curr = root;
    TreeNode* parent = nullptr;

    // traverse to rightmost (largest)
    while (curr->right != nullptr) {
        parent = curr;          // track parent
        curr = curr->right;
    }

    // Case 1: largest has left subtree
    if (curr->left != nullptr) {
        curr = curr->left;
        while (curr->right != nullptr)
            curr = curr->right;
        return curr->data;
    }

    // Case 2: second largest is parent
    return parent->data;
}



