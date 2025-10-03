#include <iostream>
#include <string>
#include <windows.h>
using namespace std;

#include "Client.h"
#include "Admin.h"
#include "Employee.h"
#include "Validation.h"
#include "FilesHelper.h"
#include "MyParser.h"
#include "FileManager.h"
#include "Screens.h"



int main()
{

    try
    {
        Screens::welcomePage();

        cout << "Now the system is starting..." << endl;
        //------------------------------------------------------------------//
 
       Screens::loginOptions();
       Screens::loginAs();
        
    }
    catch (const invalid_argument& e) {
        cout << "Validation error: " << e.what() << endl;
    }

    return 0;
}