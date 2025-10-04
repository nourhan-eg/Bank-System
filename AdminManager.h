#pragma once
#include "windows.h"
#include "Admin.h"
#include "Client.h"
#include "Employee.h"
#include "ClientManager.h"
#include "EmployeeManager.h"
#include <iostream>
class AdminManager
{
public:
    // login method
    static Admin* login(int id, string password)
    {
        for (Admin& admin : Admin::getAllAdmins())
        {
            if (admin.get_id() == id && admin.get_password() == password)
            {
                return &admin; // Return pointer to the found client
            }
        }
        return nullptr; // Return nullptr if no matching client is found
    }

    static void AdminMenu() {
        cout << "\n=============================\n";
        cout << "           Admin Menu           ";
        cout << "\n=============================\n";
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
        cout << "=============================\n";
        

    }

    // admin options  method
    static bool adminOptions(Admin* admin) {
        int option;
        char flag = 'y';

        do {
            // Display the admin menu
            AdminMenu();
            cout << "\nPlease Choose an Option...\n";
            cin >> option;

            switch (option)
            {
             // Display Information
            case 1:
            { 
                cout << admin->Display_info() << endl;
                break;
            }
            // Check Salary
            case 2:
            {
                admin->get_Salary();
                break;
            }
            // Edit Password
            case 3:
            {
                ClientManager::updatePassword(admin);
                break;
            }
            // Add New Employee
            case 4:
            {
                addEmployee(admin);
                break;
            }
            // Add New Client
            case 5:
            {
                EmployeeManager::newClient(admin);
                break;
            }

            case 6: // List All Employees
                admin->listEmployee();
                break;

            case 7:
            {// List All Clients
                admin->listClient(); // If 'admin' is an Employee pointer and has access to listClient()
                break;
            }

            case 8:
            {// Search for an Employee
                int id;
                cout << "enter employee id : ";
                cin >> id;
                Admin::searchEmployee(id);
                break;
            }

            case 9: // Search for a Client
            {
                int id;
                cout << "enter client id : ";
                cin >> id;
                Employee::searchClient(id);
                break;
            }

            // Edit Employee Information
            case 10:
            {
                cout << "enter employee id";
                editemployeeInfo(admin);
                break;
            }

            case 11: // Edit Client Information
                EmployeeManager::editClientInfo(admin);
                break;

            case 12: // Back to Admin Menu
                cout << "\nReturning to Admin Menu...\n";
                break;

            case 13: // Logout
            {
                Screens::logout();
                return false; // Exit the system
            }
               

            default: // Invalid input
                cout << "\nPlease Enter a Number Exists in the Menu!\n";
                break;
            }

            // Ask if the admin wants to perform another operation
            cout << "\nDo you Want Another Operation? (Y/N)\n";
            cin >> flag;
            system("cls");

        } while (flag == 'y' || flag == 'Y'); // Keep looping if user enters Y

        return true;
    }


    static void editemployeeInfo(Admin* admin)
    {
        int employeeId;
        cout << "Enter Client ID to edit: ";
        cin >> employeeId;

        Employee* employee = admin->searchEmployee(employeeId); // use Employee’s searchClient to search for the client id
        if (employee != nullptr)
        {
            string newName, newPassword;
            double newSalary;

            cout << "Editing employee " << employee->get_name() << endl;

            // Validate name
            cout << "Enter new name: ";
            cin >> newName;
            Validation::validate_name(newName);

            // Validate password
            cout << "Enter new password: ";
            cin >> newPassword;
            Validation::validate_password(newPassword);

            // Validate balance
            cout << "Enter new salary: ";
            cin >> newSalary;
            Validation::validate_balance(newSalary);

            // Update client
            employee->set_name(newName);
            employee->set_password(newPassword);
            employee->set_Salary(newSalary);

            cout << "employee info updated successfully! (•‿•)\n";
        }
        else
        {
            cout << "employee not found! (._.)\n";
        }
    }

        static void addEmployee( Admin* admin) {
        ofstream outFile("Admin.txt", ios::app);
        if (!outFile.is_open()) {
            cout << "Error: Cannot open admin.txt ￣へ￣" << endl;
            return;
        }
        outFile << admin->toString() << endl;
        outFile.close();
        cout << "Employee added successfully ( ﾉ ﾟｰﾟ)ﾉ" << endl;
        }

};
