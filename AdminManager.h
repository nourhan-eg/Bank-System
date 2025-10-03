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
    int option;
    char flag = 'y';

    do {
        AdminMenu(); 
        cout << "\nPlease Choose an Option...\n";
        cin >> option;
        system("cls");

        switch (option) {
            case 1: // Display Information
                cout << admin->Display_info() << endl;
                break;

            case 2: // Check Salary
                cout << "Salary = " << admin->get_Salary() << endl;
                break;

            case 3: // Edit Password
                ClientManager::updatePassword(admin);
                FileManager::updateAdmin();
                break;

            case 4: // Add New Employee
                Admin::addEmployee(*admin);
                break;

            case 5: // Add New Client
                EmployeeManager::newClient(admin);
                break;

            case 6: // List All Employees
                admin->listEmployee();
                break;

            case 7: // List All Clients
                EmployeeManager::listAllClients(admin);
                break;

            case 8: { // Search for an Employee
                int id;
                cout << "Enter Employee ID to search: ";
                cin >> id;
                Employee* emp = Admin::searchEmployee(id);
                if (emp) {
                    cout << emp->Display_info() << endl;
                } else {
                    cout << "Employee not found!\n";
                }
                break;
            }

            case 9: // Search for a Client
                EmployeeManager::searchClient(admin);
                break;

            case 10: { // Edit Employee Information
                int id;
                string name, password;
                double salary;

                cout << "Enter Employee ID to edit: ";
                cin >> id;
                cout << "Enter new name: ";
                cin >> name;
                cout << "Enter new password: ";
                cin >> password;
                cout << "Enter new salary: ";
                cin >> salary;

                admin->editEmployee(id, name, password, salary);
                break;
            }

            case 11: // Edit Client Information
                EmployeeManager::editClientInfo(admin);
                break;

            case 12: // Back to Admin Menu
                cout << "\nReturning to Admin Menu...\n";
                break;

            case 13: // Logout
                cout << "\nLogging out...\n";
                return false;

            default:
                cout << "\nPlease Enter a Valid Number!\n";
                break;
        }

        cout << "\nDo you Want Another Operation? (Y/N)\n";
        cin >> flag;
        system("cls");

    } while (flag == 'y' || flag == 'Y');

    return true;
}




};
