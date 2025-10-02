#pragma once
#define WIN32_LEAN_AND_MEAN  // Reduces the number of Windows headers included
#include <windows.h>
#include <iostream>
#include <string>
using namespace std;

class Screens {
public:
    // Displays error message for invalid menu choices
    static void invalid(int c) {
        system("cls");
        cout << "\nError: Invalid choice '" << c << "'\n";
        cout << "Please select a valid option from the menu.\n";
        Sleep(1500);
    }

    // Handles user logout with farewell message
    static void logout() {
        system("cls");
        cout << "\nLogging out...\n";
        cout << "Thank you for using our banking system!\n";
        Sleep(1000);
        system("cls");
    }
};