#pragma once
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <chrono>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <thread>

#include "Validation.h"
#include "Admin.h"
#include "Employee.h"
#include "Client.h"

using namespace std;
class ClientManager;
class EmployeeManager;
class AdminManager;

class Screens
{
public:
    // Get console width
    static int getConsoleWidth()
    {
        CONSOLE_SCREEN_BUFFER_INFO CScreenBI;
        if (!GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &CScreenBI))
        {
            return 80;
        }
        int columns = CScreenBI.srWindow.Right - CScreenBI.srWindow.Left + 1;
        return (columns > 0) ? columns : 80;
    }

    // Print text centered in the console
    static void printCentered(const string& text)
    {
        int width = getConsoleWidth();
        int pad = (width - static_cast<int>(text.size())) / 2;
        if (pad < 0)
            pad = 0;
        cout << string(static_cast<size_t>(pad), ' ') << text << endl;
    }

    // Print ASCII art centered line by line
    static void printAsciiCentered(const string& asciiArt)
    {
        stringstream ss(asciiArt);
        string line;
        while (getline(ss, line))
        {
            printCentered(line);
        }
    }

    // Safe pause that works in both interactive consoles and redirected stdin
    static void pauseScreen()
    {
        cout << "\nPress Enter to continue...";
        string dummy;
        getline(cin, dummy);
    }

    // Welcome page
    static void welcomePage()
    {
        system("cls");

        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

        // ASCII Art (Banking System)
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

        // Set text color to yellow for the ASCII art
        SetConsoleTextAttribute(hConsole, 14);
        printAsciiCentered(asciiArt);
        SetConsoleTextAttribute(hConsole, 7); // Reset color to white

        this_thread::sleep_for(chrono::seconds(3));
        system("cls");

        string stars(static_cast<size_t>(getConsoleWidth()), '=');
        cout << stars << endl;

        SetConsoleTextAttribute(hConsole, 14); // Yellow
        printCentered(" Welcome to Our Banking System ");
        SetConsoleTextAttribute(hConsole, 7); // Reset to white

        cout << endl;
        SetConsoleTextAttribute(hConsole, 3); // Aqua / Cyan
        printCentered("Created by The Mighty Zinger Lovers Team:");

        cout << endl;

        // Colored team member names
        SetConsoleTextAttribute(hConsole, 11); // Light blue
        printCentered("1. Nourhan Ezzat ");

        SetConsoleTextAttribute(hConsole, 13); // Light magenta
        printCentered("2. Mariam Mohamed");

        SetConsoleTextAttribute(hConsole, 10); // Light green
        printCentered("3. Hagar Khaled  ");

        SetConsoleTextAttribute(hConsole, 12); // Light red
        printCentered("4. Mariam Hussien");

        SetConsoleTextAttribute(hConsole, 14); // Yellow
        printCentered("5. Ahmed Ghareeb ");

        SetConsoleTextAttribute(hConsole, 9); // Blue
        printCentered("6. Abdo Sonbol   ");

        SetConsoleTextAttribute(hConsole, 7); // Reset to white
        cout << endl;

        printCentered("  Secure | Fast | Reliable  ");
        cout << stars << endl;
        cout << endl;
        printCentered("Press Enter to continue...");

        string dummy;
        getline(cin, dummy);
        system("cls");
    }

    // Login options menu
    static void loginOptions()
    {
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
    static int loginAs()
    {
        int choice;
        do
        {
            choice = Validation::readInt("Enter choice: ");

            if (!Validation::validate_choice(choice, 0, 3))
            {
                cout << "Invalid choice! Please choose between 0, 1, 2, or 3.\n";
            }
        } while (!Validation::validate_choice(choice, 0, 3));

        return choice;
    }

    // Invalid menu choice
    static void invalid(int c)
    {
        system("cls");
        cout << "\nError: Invalid choice '" << c << "'\n";
        cout << "Please select a valid option from the menu.\n";
        this_thread::sleep_for(chrono::milliseconds(1500));
    }

    // Logout
    static void logout()
    {
        system("cls");
        cout << "\nLogging out...\n";
        cout << "Thank you for using our banking system!\n";
        this_thread::sleep_for(chrono::seconds(1));
        system("cls");
    }

    // Login screen
    static void loginScreen(int c);

    // Run the app
    static void runApp()
    {
        welcomePage();
        bool running = true;
        while (running)
        {
            loginOptions();
            int choice = loginAs();

            if (choice == 0)
            {
                cout << "\nExiting application. Goodbye!\n";
                running = false;
            }
            else
            {
                loginScreen(choice);
            }
        }
    }
};
