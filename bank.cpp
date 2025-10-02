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


int getConsoleWidth() {
    CONSOLE_SCREEN_BUFFER_INFO CScreenBI;
    int columns;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &CScreenBI);
    columns = CScreenBI.srWindow.Right - CScreenBI.srWindow.Left + 1;
    return columns;
}

// Print text centered in the console
void printCentered(string text) {
    int width = getConsoleWidth();
    int pad = (width - text.size()) / 2;
    for (int i = 0; i < pad; i++) cout << " ";
    cout << text << endl;

}

void welcomePage() {
    system("cls");
    cout << R"(
 /$$$$$$$                      /$$       /$$                           
| $$__  $$                    | $$      |__/                           
| $$  \ $$  /$$$$$$  /$$$$$$$| $$   /$$ /$$ /$$$$$$$   /$$$$$$       
| $$$$$$$  |____  $$| $$__  $| $$  /$$/| $$| $$__  $$ /$$__  $$      
| $$__  $$  /$$$$$$$| $$  \ $| $$$$$$/ | $$| $$  \ $$| $$  \ $$      
| $$  \ $$ /$$__  $$| $$  | $| $$_  $$ | $$| $$  | $$| $$  | $$      
| $$$$$$$/|  $$$$$$$| $$  | $| $$ \  $$| $$| $$  | $$|  $$$$$$$      
|_______/  \_______/|__/  |__|__/  \__/|__/|__/  |__/ \____  $$      
                                                      /$$  \ $$      
                                                        $$$$$$/       
  /$$$$$$  /$$     /$$  /$$$$$$  /$$$$$$$$ /$$$$$$$$ /$$      /$$
 /$$__  $$|  $$   /$$/ /$$__  $$|__  $$__/| $$_____/| $$$    /$$$
| $$  \__/ \  $$ /$$/ | $$  \__/   | $$   | $$      | $$$$  /$$$$
|  $$$$$$   \  $$$$<  |  $$$$$$    | $$   | $$$$$   | $$ $$/$$ $$
 \____  $$   \  $$ \   \____  $$   | $$   | $$__/   | $$  $$$| $$
 /$$  \ $$    | $$  \  /$$  \ $$   | $$   | $$      | $$\  $ | $$
|  $$$$$$/    | $$   \|  $$$$$$/   | $$   | $$$$$$$$| $$ \/  | $$
 \______/     |__/    \______/    |__/   |________/|__/     |__/
    )" << endl;

    Sleep(3000);  // Wait for 3 seconds
    system("cls");

    string stars(getConsoleWidth(), '=');
    cout << stars << endl;
    printCentered(" Welcome to Our Banking System ");
    cout << endl;
    
    // Team information with proper formatting
    printCentered("Created by The Mighty Zinger Lovers Team");
    cout << endl;
    printCentered("1. Nourhan Ezzat ");
    printCentered("2. Mariam Mohamed");
    printCentered("3. Hagar Khaled  ");
    printCentered("4. Mariam Hussien");
    printCentered("5. Abdo Sonbol  ");
    printCentered("6. Ahmed Ghareeb");
    cout << endl;
    
    printCentered("  Secure | Fast | Reliable  ");
    cout << stars << endl;
    cout << endl;
    printCentered("Press Enter to continue...");

    cin.ignore();
    system("cls");
}

int main()
{

    try
    {
        welcomePage();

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