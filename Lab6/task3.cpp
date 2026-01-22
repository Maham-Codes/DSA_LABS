#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

/*---------------------------------------------------------
    TASK 3: Peak Element in 2D Array (O(n log n))
----------------------------------------------------------*/

// Finding index of maximum element in a given column
int findMaxInColumn(int** arr, int rows, int col) {
    int maxIndex = 0;
    for (int i = 1; i < rows; i++) {
        if (arr[i][col] > arr[maxIndex][col])
            maxIndex = i;
    }
    return maxIndex;
}

// Recursive function to find a peak element in 2D array
int findPeak2D(int** arr, int rows, int cols, int mid) {
    int maxRow = findMaxInColumn(arr, rows, mid);

    if ((mid == 0 || arr[maxRow][mid] >= arr[maxRow][mid - 1]) &&
        (mid == cols - 1 || arr[maxRow][mid] >= arr[maxRow][mid + 1]))
        return arr[maxRow][mid];

    else if (mid > 0 && arr[maxRow][mid - 1] > arr[maxRow][mid])
        return findPeak2D(arr, rows, cols, mid - cols / 4);
    else
        return findPeak2D(arr, rows, cols, mid + cols / 4);
}

int main() {
    cout << "TASK 3: Peak Element \n";

    int rows = 4, cols = 5;

    // Allocate 2D array dynamically
    int** arr = new int*[rows];
    for (int i = 0; i < rows; i++)
        arr[i] = new int[cols];

    // Fill sample data
    int data[4][5] = {
        {10, 8, 10, 10, 6},
        {14, 13, 12, 11, 15},
        {15, 9, 11, 21, 14},
        {16, 17, 19, 20, 18}
    };

    for (int i = 0; i < rows; i++)
        for (int j = 0; j < cols; j++)
            arr[i][j] = data[i][j];

    // Print matrix
    cout << "Matrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++)
            cout << arr[i][j] << "\t";
        cout << endl;
    }

    // Timing the peak finding
    auto start = high_resolution_clock::now();
    int peak = findPeak2D(arr, rows, cols, cols / 2);
    auto end = high_resolution_clock::now();
    auto duration = duration_cast<microseconds>(end - start).count();

    cout << "\nPeak element found: " << peak << endl;
    cout << "Time taken: " << duration / 1000.0 << " ms" << endl;

    // Free memory
    for (int i = 0; i < rows; i++)
        delete[] arr[i];
    delete[] arr;

    system("pause");
    return 0;
}
