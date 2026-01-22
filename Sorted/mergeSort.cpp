#include <iostream>
#include <vector>

using namespace std;

// merge two sorted vectors
vector<int> merge(vector<int> &a, vector<int> &b) {
    vector<int> result;
    int i = 0, j = 0;

    while (i < a.size() && j < b.size()) {
        if (a[i] < b[j])
            result.push_back(a[i++]);
        else
            result.push_back(b[j++]);
    }

    while (i < a.size())
        result.push_back(a[i++]);

    while (j < b.size())
        result.push_back(b[j++]);

    return result;
}

// merge sort
vector<int> mergeSort(vector<int> &arr) {
    if (arr.size() <= 1)
        return arr;

    int mid = arr.size() / 2;

    vector<int> left(arr.begin(), arr.begin() + mid);
    vector<int> right(arr.begin() + mid, arr.end());

    left = mergeSort(left);
    right = mergeSort(right);

    return merge(left, right);
}

int main() {
    vector<int> arr = {7, 3, 9, 2, 5};

    cout << "Original:\n";
    for (int x : arr) cout << x << " ";

    arr = mergeSort(arr);

    cout << "\nSorted:\n";
    for (int x : arr) cout << x << " ";

    return 0;
}
