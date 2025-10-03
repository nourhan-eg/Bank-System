#pragma once
#define WIN32_LEAN_AND_MEAN  
#include <windows.h>
#include <iostream>
#include <string>
#include <sstream>
#include <limits>
#include <thread>
#include <chrono>

#include "Validation.h"
#include "AdminManager.h"
//#include "EmployeeManager.h"
//#include "ClientManager.h"
#include "Admin.h"
#include "Employee.h"
#include "Client.h"

using namespace std;

class Screens {
public:

    // Get console width
    static int getConsoleWidth() {
        CONSOLE_SCREEN_BUFFER_INFO CScreenBI;
        int columns;
        GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &CScreenBI);
        columns = CScreenBI.srWindow.Right - CScreenBI.srWindow.Left + 1;
        return columns;
    }

    // Print text centered in the console
    static void printCentered(const string& text) {
        int width = getConsoleWidth();
        int pad = (width - (int)text.size()) / 2;
        if (pad < 0) pad = 0;
        cout << string(pad, ' ') << text << endl;
    }

    // Print ASCII art centered line by line
    static void printAsciiCentered(const string& asciiArt) {
        stringstream ss(asciiArt);
        string line;
        while (getline(ss, line)) {
            printCentered(line);
        }
    }

    // Welcome page
    static void welcomePage() {
        system("cls");
        string asciiArt = R"(
 /$$$$$$$                      /$$       /$$                           
| $$__  $$                    | $$      |__/                           
| $$  \ $$  /$$$$$$  /$$$$$$$ | $$   /$$ /$$ /$$$$$$$   /$$$$$$        
| $$$$$$$  |____  $$| $$__  $$| $$  /$$/| $$| $$__  $$ /$$__  $$       
| $$__  $$  /$$$$$$$| $$  \ $$| $$$$$$/ | $$| $$  \ $$| $$  \ $$       
| $$  \ $$ /$$__  $$| $$  | $$| $$_  $$ | $$| $$  | $$| $$  | $$       
| $$$$$$$/|  $$$$$$$| $$  | $$| $$ \  $$| $$| $$  | $$|  $$$$$$$       
|_______/  \_______/|__/  |__|__/  \__/|__/|__/  |__/ \____  $$       
                                                      /$$  \ $$       
                                                        $$$$$$/        
  /$$$$$$  /$$     /$$  /$$$$$$  /$$$$$$$$ /$$$$$$$$ /$$      /$$      
 /$$__  $$|  $$   /$$/ /$$__  $$|__  $$__/| $$_____/| $$$    /$$$      
| $$  \__/ \  $$ /$$/ | $$  \__/   | $$   | $$      | $$$$  /$$$$      
|  $$$$$$   \  $$$$/  |  $$$$$$    | $$   | $$$$$   | $$ $$/$$ $$      
 \____  $$   \  $$/    \____  $$   | $$   | $$__/   | $$  $$$| $$      
 /$$  \ $$    | $$     /$$  \ $$   | $$   | $$      | $$\  $ | $$      
|  $$$$$$/    | $$    |  $$$$$$/   | $$   | $$$$$$$$| $$ \/  | $$      
 \______/     |__/     \______/    |__/   |________/|__/     |__/      
    )";

        printAsciiCentered(asciiArt);

        this_thread::sleep_for(chrono::seconds(3)); // Portable sleep
        system("cls");

        string stars(getConsoleWidth(), '=');
        cout << stars << endl;
        printCentered(" Welcome to Our Banking System ");
        cout << endl;

        printCentered("Created by The Programming Lovers Team");

        cout << endl;
        printCentered("1. Nourhan Ezzat");
        printCentered("2. Mariam Mohamed");
        printCentered("3. Hagar Khaled");
        printCentered("4. Mariam Hussien");
        printCentered("5. Ahmed Ghareeb");
        printCentered("6. Abdo Sonbol");
        cout << endl;

        printCentered("  Secure | Fast | Reliable  ");
        cout << stars << endl;
        cout << endl;
        printCentered("Press Enter to continue...");

        cin.ignore();
        system("cls");
    }

    // Login options menu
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
        do {
            cout << "Enter choice: ";
            cin >> choice;

            if (!Validation::validate_choice(choice, 0, 3)) {
                cout << "Invalid choice! Please choose between 0, 1, 2, or 3.\n";
            }
        } while (!Validation::validate_choice(choice, 0, 3));

        return choice;
    }

    // Invalid menu choice
    static void invalid(int c) {
        system("cls");
        cout << "\nError: Invalid choice '" << c << "'\n";
        cout << "Please select a valid option from the menu.\n";
        this_thread::sleep_for(chrono::milliseconds(1500));
    }

    // Logout
    static void logout() {
        system("cls");
        cout << "\nLogging out...\n";
        cout << "Thank you for using our banking system!\n";
        this_thread::sleep_for(chrono::seconds(1));
        system("cls");
    }

    // Login screen
    static void loginScreen(int c) {
        int id;
        string password;

        switch (c) {
        case 1: { // Client login
            cout << "\n--- Client Login ---\n";
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Password: ";
            cin >> password;

            if (Client* client = ClientManager::login(id, password)) {
                ClientManager::clientOptions(client); // must take Client*
            }
            else {
                cout << "Invalid Client credentials \n";
            }
            break;
        }

        case 2: { // Employee login
            cout << "\n--- Employee Login ---\n";
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Password: ";
            cin >> password;

            if (Employee* emp = EmployeeManager::login(id, password)) {
                EmployeeManager::employeeOptions(emp); // must take Employee*
            }
            else {
                cout << "Invalid Employee credentials \n";
            }
            break;
        }

        case 3: { // Admin login
            cout << "\n--- Admin Login ---\n";
            cout << "Enter ID: ";
            cin >> id;
            cout << "Enter Password: ";
            cin >> password;

            if (Admin* admin = AdminManager::login(id, password)) {
                AdminManager::adminOptions(admin); // must take Admin*
            }
            else {
                cout << "Invalid Admin credentials \n";
            }
            break;
        }

        default:
            invalid(c);
            break;
        }
    }

    // Run the app
    static void runApp() {
        welcomePage();
        bool running = true;
        while (running) {
            loginOptions();
            int choice = loginAs();

            if (choice == 0) {
                cout << "\nExiting application. Goodbye!\n";
                running = false;
            }
            else {
                loginScreen(choice);
                logout();
            }
        }
    }

};
