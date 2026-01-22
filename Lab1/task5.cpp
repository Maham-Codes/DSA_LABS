#include <iostream> 
using namespace std;
//Function to swap values at two pointers
void swapByPointers(int *a, int *b){
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}
//Function to swap values at two pointers
void swapByPtoP(int **a, int **b){
    int temp = **a;
    **a = **b;
    **b = temp;
}
int main()
{
int a=5, b=10;  
int *pa=&a; //pa and pb are pointer variables of type int. 
int *pb=&b; 
int **ppa=&pa; //ppa and ppb are called double pointers or pointers-to-pointers. 
int **ppb=&pb; 
cout<<"Value of a = "<<a<<endl;
cout<<"Value of b = "<<b<<endl;
swapByPointers(pa, pb); //Swapping values at two pointers
cout<<"Value of a after swap = "<<a<<endl;
cout<<"Value of b after swap = "<<b<<endl;

swapByPtoP(ppa, ppb); //Swapping values at two pointers-to-pointers
cout<<"Value of a after swap by pointer to pointer = "<<a<<endl;
cout<<"Value of b after swap by pointer to pointer = "<<b<<endl;
    system("pause");
    return 0;
}

