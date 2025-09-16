
#include<iostream>
using namespace std ;

#include"Client.h"
#include"Admin.h"
#include"Employee.h"
#include"Validation.h"

int main()
{

try {
    // Client c(123,"Nourhan","15320019",2500);
    // Admin a(124, "Hagar", "456789032", 5500);
    // Employee m(125, "Ahmed", "987654321", 5000);

    // //c.withdraw(1500);
    // a.set_Salary(5000);

    // cout << c.Display_info() << endl;
    // cout << a.Display_info() << endl;
    fstream clientsFile("Clients.txt", ios::app);

    if (clientsFile.is_open()) {
        cout << "Clients.txt created successfully!" << endl;
        clientsFile.close();
    }
}
catch (const invalid_argument& e) {

    cout << "Validation error: " << e.what() << endl;
}

    return 0;
}