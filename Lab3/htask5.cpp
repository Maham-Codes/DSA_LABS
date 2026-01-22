#include <iostream>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

// Comparator using frequency + length
struct Cmp {
    map<int,int>& freq;
    Cmp(map<int,int>& f) : freq(f) {}
    bool operator()(const vector<int>& a, const vector<int>& b) {
        if (freq[a.size()] != freq[b.size()])
            return freq[a.size()] < freq[b.size()]; // rarer first
        return a.size() < b.size(); // tie-break by length
    }
};

int main() {
    vector<vector<int>> lists = {
        {1, 2, 3},
        {4, 5},
        {6, 7, 8},
        {9, 10, 11, 12},
        {13, 14},
        {15}
    };

    // counting frequency of each length
    map<int,int> freq;
    for (auto &lst : lists)
        freq[lst.size()]++;

    cout << "Original:\n";
    for (auto &lst : lists) {
        cout << "[ ";
        for (int x : lst) cout << x << " ";
        cout << "]\n";
    }

    // sort by custom comparator
    sort(lists.begin(), lists.end(), Cmp(freq));

    cout << "\nSorted by frequency of length:\n";
    for (auto &lst : lists) {
        cout << "[ ";
        for (int x : lst) cout << x << " ";
        cout << "]\n";
    }
    system("Pause");
    return 0;
}
