#include<string>
#include<sstream>
#include<iostream>
#include<fstream>
#include <string>
#include <windows.h>
using namespace std;

#include"Client.h"
#include"Admin.h"
#include"Employee.h"
#include"Validation.h"
#include "FilesHelper.h"
#include "MyParser.h"

int getConsoleWidth() {
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    int columns;
    GetConsoleScreenBufferInfo(GetStdHandle(STD_OUTPUT_HANDLE), &csbi);
    columns = csbi.srWindow.Right - csbi.srWindow.Left + 1;
    return columns;
}

// تطبع النّص في النص
void printCentered(string text) {
    int width = getConsoleWidth();
    int pad = (width - text.size()) / 2;
    for (int i = 0; i < pad; i++) cout << " ";
    cout << text << endl;
}

// صفحة الترحيب
void welcomePage() {
    system("cls");

    string stars(getConsoleWidth(), '*'); 
    cout << stars << endl;

    printCentered(" Welcome to Our Banking System ");
    cout << endl;
    printCentered("Created by: MY Team");
    cout << endl;
    printCentered(" Secure | Fast | Reliable ");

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
        string person;
        cout << "Do You Client or Employee or Admin : ";
        cin >> person;
        cin.ignore();

        if (person == "client" || person == "Client")
        {
            string client_data;
            cout << "Enter client data in format: id|name|password|balance : ";
            getline(cin, client_data);

            vector<string> split_data = MyParser::split(client_data);

            if (split_data.size() < 4) {
                cout << " Invalid input format. Please use: id|name|password|balance\n";
                return 1;
            }

            Validation::validate_name(split_data[1]);
            Validation::validate_password(split_data[2]);
            Validation::validate_balance(stod(split_data[3]));


            fstream clientsFile("Clients.txt", ios::app);

            if (clientsFile.is_open()) 
            {
             
                clientsFile << client_data << endl;
                cout << "Clients.txt created successfully!" << endl;
                clientsFile.close();
            }

            FilesHelper::saveLastId("ClientsLastId.txt", stoi( split_data[0]) );
            int lastId = FilesHelper::getLast("ClientsLastId.txt");
            cout << "Last saved ID = " << lastId << endl;
        }
        else
        {
            cout << "invalid input :";
        }
       
    }

    catch (const invalid_argument& e) {

        cout << "Validation error: " << e.what() << endl;
    }

    return 0;
}