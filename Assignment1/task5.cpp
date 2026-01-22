#include<iostream>
using namespace std;

int main(){
    int rows, cols;
   cout<<"Enter number of rows: "; 
    cin>>rows;
    cout<<"Enter number of columns: ";
    cin>>cols;
    
    int** matrix = new int*[rows];  // row pointers

    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];  // each row
    }

    cout << "\nFilling matrix with row*col values...\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = (i+1) * (j+1);
        }
    }

    cout << "\nMatrix:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }

    for (int i = 0; i < rows; i++) {
        delete[] matrix[i];   // free each row
    }
    delete[] matrix;          // free row pointers
    matrix = nullptr;

    system("pause");
    return 0;
}