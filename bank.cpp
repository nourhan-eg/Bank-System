#include <iostream>
#include <string>
#include <windows.h>
#include <sstream>
#include <stdexcept>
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
    try {
       
        Screens::runApp();

    }
    catch (const std::invalid_argument& e) {
        cout << "Validation error: " << e.what() << endl;
    }

    return 0;
}
