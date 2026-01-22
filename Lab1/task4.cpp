#include <iostream>
using namespace std;            
int main() 
{
int x[4] = {0,4,6,9}; 
int *p, a=3; 
p=x; 
(*p)++; 
cout<<*p<<endl; 
cout<<*(p+1)<<endl; 
p++; 
*p=*p+a; 
cout<<*p<<endl; 
p=p+2; //What is happening here? p = p + 2; moves the pointer two elements forward in the array, so it points from x[1] to x[3].
cout<<*p<<endl; 

system("pause");
return 0;   
}