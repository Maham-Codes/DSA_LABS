#include <iostream>
using namespace std;
int main()
{
    int list[5]={3,6,9,12,15}; 
    int *pArr= list; 

    cout<<"Array elements are: ";
    for(int i=0; i<5; i++)
    {
        cout<<*(pArr + i)<<" ";
    }
    cout<<endl;
    system("pause");
    return 0;
}