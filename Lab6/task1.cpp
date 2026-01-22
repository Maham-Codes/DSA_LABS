#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

/*---------------------------------------------------------
    TASK 1: Fibonacci (Recursive vs Iterative)
----------------------------------------------------------*/

// Recursive Fibonacci
long long fibRecursive(int n) {
    if (n <= 1)
        return n;
    return fibRecursive(n - 1) + fibRecursive(n - 2);
}

// Iterative Fibonacci
long long fibIterative(int n) {
    if (n <= 1)
        return n;
    long long a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    cout << "TASK 1: Fibonacci \n";
    cout << "n\tRecursive Time (ms)\tIterative Time (ms)\n";
    cout << "--------------------------------------------------------\n";

    int testValues[] = {5, 10, 20, 30, 35};
    int size = sizeof(testValues) / sizeof(testValues[0]);

    for (int i = 0; i < size; i++) {
        int n = testValues[i];

        // Recursive timing
        auto startR = high_resolution_clock::now();
        fibRecursive(n);
        auto endR = high_resolution_clock::now();
        auto durationR = duration_cast<microseconds>(endR - startR).count();

        // Iterative timing
        auto startI = high_resolution_clock::now();
        fibIterative(n);
        auto endI = high_resolution_clock::now();
        auto durationI = duration_cast<microseconds>(endI - startI).count();

        cout << n << "\t" << durationR / 1000.0 << "\t\t\t" << durationI / 1000.0 << endl;
    }
    system("pause");
    return 0;
}
