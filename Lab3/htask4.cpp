#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

bool cmp(const vector<int>& a, const vector<int>& b) {
    return a.size() < b.size(); // sort by length
}

int main() {
    vector<vector<int>> lists = {
        {1, 2, 3},
        {4, 5},
        {6, 7, 8, 9},
        {9}
    };

    cout << "Original:\n";
    for (auto &lst : lists) {
        cout << "[ ";
        for (int x : lst) cout << x << " ";
        cout << "]\n";
    }

    sort(lists.begin(), lists.end(), cmp);

    cout << "\nSorted by length:\n";
    for (auto &lst : lists) {
        cout << "[ ";
        for (int x : lst) cout << x << " ";
        cout << "]\n";
    }
    system("Pause");
    return 0;
}
