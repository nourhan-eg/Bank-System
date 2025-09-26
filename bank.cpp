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

// welcome page function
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

            if (client_data.empty()) {
                cout << "Input cannot be empty. Please provide valid client data.\n";
                return 1;
            }

            if (client_data.find('|') == string::npos) {
                cout << " Invalid input format. Please use: id|name|password|balance\n";
                return 1;
            }

            if (Employee::searchClient(stoi(client_data.substr(0, client_data.find('|')))) != nullptr) {
                cout << "A client with this ID already exists. Please use a different ID.\n";
                return 1;
            }

            vector<string> split_data = MyParser::split(client_data);

            if (split_data.size() < 4) {
                cout << " Invalid input format. Please use: id|name|password|balance\n";
                return 1;
            }

            Validation::validate_name(split_data[1]);
            Validation::validate_password(split_data[2]);
            Validation::validate_balance(stod(split_data[3]));
            //para constructor
            Client newClient(
                stoi(split_data[0]),   // id
                split_data[1],         // name
                split_data[2],         // password
                stod(split_data[3])    // balance
            );

            FileManager fileManager;
            fileManager.addClient(newClient);

            FilesHelper::saveLastId("ClientsLastId.txt", stoi(split_data[0]));
            int lastId = FilesHelper::getLast("ClientsLastId.txt");
            cout << "Last saved ID = " << lastId << endl;
        }

            else if (person == "admin" || person == "Admin")
            {
                string admin_data;
<<<<<<< HEAD
                cout << "Enter admin data in format: id|name|password|balance : ";
=======
                cout << "Enter Admin data in format: id|name|password|balance : ";
>>>>>>> 735011b106415664b0c3a617f79effcd144d3db5
                getline(cin, admin_data);
                //there are only one admin in the system

                if (admin_data.empty()) {
                    cout << "Input cannot be empty. Please provide valid client data.\n";
                    return 1;
                }

                if (admin_data.find('|') == string::npos) {
                    cout << " Invalid input format. Please use: id|name|password|salary\n";
                    return 1;
                }

                vector<string> split_data = MyParser::split(admin_data);

                if (split_data.size() < 4) {
                    cout << " Invalid input format. Please use: id|name|password|salary\n";
                    return 1;
                }

                Validation::validate_name(split_data[1]);
                Validation::validate_password(split_data[2]);
                Validation::validate_salary(stod(split_data[3]));
                //para constructor
                Admin newAdmin(
                    stoi(split_data[0]),   // id
                    split_data[1],         // name
                    split_data[2],         // password
                    stod(split_data[3])    // salary
                );

                FileManager fileManager;
                fileManager.addAdmin(newAdmin);

            }

            else if (person == "employee" || person == "Employee")
            {
                string employee_data;
<<<<<<< HEAD
                cout << "Enter employee data in format: id|name|password|balance : ";
=======
                cout << "Enter Admin data in format: id|name|password|balance : ";
>>>>>>> 735011b106415664b0c3a617f79effcd144d3db5
                getline(cin, employee_data);

                if (employee_data.empty()) {
                    cout << "Input cannot be empty. Please provide valid client data.\n";
                    return 1;
                }

                if (employee_data.find('|') == string::npos) {
                    cout << " Invalid input format. Please use: id|name|password|salary\n";
                    return 1;
                }

                if (Admin::searchEmployee(stoi(employee_data.substr(0, employee_data.find('|')))) != nullptr) {
                    cout << "A Employee with this ID already exists. Please use a different ID.\n";
                    return 1;
                }
                vector<string> split_data = MyParser::split(employee_data);

                if (split_data.size() < 4) {
                    cout << " Invalid input format. Please use: id|name|password|salary\n";
                    return 1;
                }

                Validation::validate_name(split_data[1]);
                Validation::validate_password(split_data[2]);
                Validation::validate_salary(stod(split_data[3]));
                //para constructor
                Employee newEmployee(
                    stoi(split_data[0]),   // id
                    split_data[1],         // name
                    split_data[2],         // password
                    stod(split_data[3])    // salary
                );

                FileManager fileManager;
                fileManager.addEmployee(newEmployee);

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