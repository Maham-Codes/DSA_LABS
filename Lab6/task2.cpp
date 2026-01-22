#include <iostream>
#include <chrono>
using namespace std;
using namespace std::chrono;

/*---------------------------------------------------------
    TASK 2: Factorial (Recursive vs Iterative)
----------------------------------------------------------*/

// Recursive Factorial
long long factRecursive(int n) {
    if (n == 0)
        return 1;
    return n * factRecursive(n - 1);
}

// Iterative Factorial
long long factIterative(int n) {
    long long result = 1;
    for (int i = 1; i <= n; i++)
        result *= i;
    return result;
}

int main() {
    cout << "TASK 2: Factorial \n";
    cout << "n\tRecursive Time (ms)\tIterative Time (ms)\n";
    cout << "--------------------------------------------------------\n";

    int testValues[] = {5, 10, 15, 20, 25};
    int size = sizeof(testValues) / sizeof(testValues[0]);

    for (int i = 0; i < size; i++) {
        int n = testValues[i];

        // Recursive timing
        auto startR = high_resolution_clock::now();
        factRecursive(n);
        auto endR = high_resolution_clock::now();
        auto durationR = duration_cast<microseconds>(endR - startR).count();

        // Iterative timing
        auto startI = high_resolution_clock::now();
        factIterative(n);
        auto endI = high_resolution_clock::now();
        auto durationI = duration_cast<microseconds>(endI - startI).count();

        cout << n << "\t" << durationR / 1000.0 << "\t\t\t" << durationI / 1000.0 << endl;
    }
    system("pause");
    return 0;
}
