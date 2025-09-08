
#include<iostream>
using namespace std ;

#include"Client.h"

int main()
{
    Client c(123,"Nourhan","1532001",2500);
    Client x(555,"mariam","12345678",5000);
    
    //c.withdraw(1500);
    c.transferTo(500,x);

    cout<<c.Display_info()<<endl;

    return 0;
}