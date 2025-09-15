
#include<iostream>
using namespace std ;

#include"Client.h"
#include"Admin.h"
#include"Employee.h"
#include"Validation.h"

int main()
{
 int nour;
 cout<<"enter n" ;
 cin>>nour;

try {
    Client c(123,"Nourhan","15320019",2500);
    Client x(555,"Mariam","12345678",5000);
    Admin a(124, "Hagar", "456789032", 5500);
    Employee m(125, "Ahmed", "987654321", 5000);

    //c.withdraw(1500);
    a.set_Salary(5000);

    cout << c.Display_info() << endl;
    cout << a.Display_info() << endl;
}
catch (const invalid_argument& e) {

    cout << "Validation error: " << e.what() << endl;
}

    return 0;
}