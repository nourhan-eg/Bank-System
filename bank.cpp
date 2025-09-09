
#include<iostream>
using namespace std ;

#include"Client.h"
#include"Admin.h"
#include"Employee.h"

int main()
{
    Client c(123,"Nourhan","15320013",2500);
    Client x(555,"mariam","12345678",5000);
    Admin a(124,"Hagar","456789032",4000);
    
    //c.withdraw(1500);
    c.transferTo(500,x);
    
    a.set_Salary(5000);

    //cout<<c.Display_info()<<endl;
    cout<<a.Display_info()<<endl;

    return 0;
}