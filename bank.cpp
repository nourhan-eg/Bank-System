#include <iostream>
#include <stdexcept>
#include <string>

#include "Screens.h"

using namespace std;

int main()
{
    try {
        Screens::runApp();
    }
    catch (const std::invalid_argument& e) {
        cout << "Validation error: " << e.what() << endl;
    }
    catch (const std::exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
