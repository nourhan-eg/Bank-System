
#include<iostream>
using namespace std ;
#include"Client.h"

int main()
{
    Client c;
    Person p(203, "hagar", "1234");

    cout<<p.Display_info()<<endl;

    return 0;
}