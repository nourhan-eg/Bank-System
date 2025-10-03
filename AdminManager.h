#pragma once
#include "Admin.h"
#include "Client.h"
#include "FileManager.h"
#include "EmployeeManager.h"
#include "ClientManager.h"
#include <iostream>

class AdminManager {
private:
    // Make constructor and destructor private since all methods are static
    AdminManager() {}
    ~AdminManager() {}

public:
    // Prevent copying
    AdminManager(const AdminManager&) = delete;
    AdminManager& operator=(const AdminManager&) = delete;

	// login method
	static Admin* login(int id, string password)
	{
		for (Admin &admin : Admin::getAllAdmins())
		{
			if (admin.get_id() == id && admin.get_password() == password)
			{
				return &admin; // Return pointer to the found client
			}
		}
		return nullptr; // Return nullptr if no matching client is found
	}

	// Displays the Admin menu options
	static void AdminMenu(){

        cout << "(1) Display Information\n";
        cout << "(2) Check Salary\n";
        cout << "(3) Edit Password\n";
        cout << "(4) Add New Employee\n";
        cout << "(5) Add New Client\n";
        cout << "(6) List All Employees\n";
        cout << "(7) List All Clients\n";
        cout << "(8) Search for an Employee\n";
        cout << "(9) Search for a Client\n";
        cout << "(10) Edit Employee Information\n";
        cout << "(11) Edit Client Information\n";
        cout << "(12) Back to Admin Menu\n";
        cout << "(13) Logout\n";

    }

    // admin options  method
    static bool adminOptions(Admin* admin) {
    AdminMenu();
    cout << "\nPlease Choose an Option...\n";
    int option;
    cin >> option;
    FileManager f;

    switch (option) {
        case 1:
            system("cls");
            admin->Display_info();
            break;

        case 2:
            system("cls");
            admin->checkSalary();
            break;

        case 3:
            system("cls");
            ClientManager::editPassword(admin);
            f.updateAdmin();
            break;

        case 4:
            system("cls");
            newEmployee(admin);
            break;

        case 5:
            system("cls");
            EmployeeManager::newClient(admin);
            break;

        case 6:
            system("cls");
            listAllEmployees(admin);
            break;

        case 7:
            system("cls");
            EmployeeManager::listAllClients(admin);
            break;

        case 8:
            system("cls");
            searchForEmployee(admin);
            break;

        case 9:
            system("cls");
            EmployeeManager::searchForClient(admin);
            break;

        case 10:
            system("cls");
            editEmployeeInfo(admin);
            break;

        case 11:
            system("cls");
            EmployeeManager::editClientInfo(admin);
            break;

        case 12:
            system("cls");
            back(admin);
            break;

        case 13:
            system("cls");
            return false;
            break;

        default:
            system("cls");
            cout << "\nPlease Enter a Number Exists in the Menu!\n";
            back(admin);
            break;
    }

    char flag = 'y';
    if (flag == 'y' || flag == 'Y') {
        cout << "\nDo you Want Another Operation?(Y/N)\n";
        cin >> flag;
        system("cls");

        if (flag == 'y' || flag == 'Y') {
            adminOptions(admin);
        } else {
            return false;
        }
    }
    return true;
}


    


};
