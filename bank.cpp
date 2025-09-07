
#include<iostream>
using namespace std ;

#include"Client.h"

int main()
{
    Client c(123,"Nourhan","1532001",2500);
    
    Person p(203, "hagar", "1234");

    cout<<p.Display_info()<<endl;

    return 0;
}