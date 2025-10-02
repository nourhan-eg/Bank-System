#pragma once
#define WIN32_LEAN_AND_MEAN  // Reduces the number of Windows headers included
#include <windows.h>
#include <iostream>
#include <string>
#include "Validation.h"
using namespace std;

class Screens {
public:
    // login options
    static void loginOptions() {
        cout << "=============================\n";
        cout << "        Login Options        \n";
        cout << "=============================\n";
        cout << "1. Client\n";
        cout << "2. Employee\n";
        cout << "3. Admin\n";
        cout << "0. Exit\n";
        cout << "=============================\n";
    }

    // login as 
    static int loginAs() {
        int choice;
        do{
            cout << "Enter choice: ";
            cin >> choice;

            if(!Validation::validate_choice(choice, 0, 3)){
                cout << "Invalid choice! choose between 1, 2 and 3 only!";
            }
        } while (!Validation::validate_choice(choice, 0, 3));

        return choice;
    }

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