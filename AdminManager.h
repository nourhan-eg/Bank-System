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
    static Admin *login(int id, string password)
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

    static void AdminMenu()
    {
        cout << "\n====================================\n";
        cout << "               Admin Menu               ";
        cout << "\n====================================\n";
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
    static bool adminOptions(Admin *admin)
    {
        int option;
        char flag = 'y';

        do
        {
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
                cout << "Salary: " << admin->get_Salary() << endl;
                break;
            }
            case 3: // Edit Password
            {
                string newPassword;
                cout << "Enter new password: ";
                cin >> newPassword;
                try
                {
                    Validation::validate_password(newPassword);
                    admin->set_password(newPassword);
                    cout << "Password updated successfully!\n";
                }
                catch (const std::invalid_argument &e)
                {
                    cout << "Validation error: " << e.what() << endl;
                }
                break;
            }
            case 4: // Add New Employee
            {
                int id;
                string name, password;
                double salary;
                cout << "Enter Employee ID: ";
                cin >> id;
                cout << "Enter Employee Name: ";
                cin >> name;
                try
                {
                    Validation::validate_name(name);
                    cout << "Enter Employee Password: ";
                    cin >> password;
                    Validation::validate_password(password);
                    cout << "Enter Employee Salary: ";
                    cin >> salary;
                    Validation::validate_salary(salary);
                    Employee newEmp(id, name, password, salary);
                    Admin::addEmployee(newEmp);
                    cout << "Employee added successfully!\n";
                }
                catch (const std::invalid_argument &e)
                {
                    cout << "Validation error: " << e.what() << endl;
                }
                break;
            }
            case 5: // Add New Client
                cout << "Only employees can add clients. Please use employee login.\n";
                break;

            case 6: // List All Employees
                admin->listEmployee();
                break;

            case 7: // List All Clients
            {
                Employee::listClient(); // Assuming this is a static method
                break;
            }

            case 8: // Search for an Employee
            {
                int id;
                cout << "Enter employee ID: ";
                cin >> id;

                Employee *emp = Admin::searchEmployee(id);
                if (emp)
                {
                    cout << emp->Display_info() << endl;
                }
                else
                {
                    cout << "Employee not found!\n";
                }
                break;
            }

            case 9: // Search for a Client
            {
                int id;
                cout << "Enter client ID: ";
                cin >> id;
                Client *client = Employee::searchClient(id);
                if (client)
                {
                    cout << client->Display_info() << endl;
                    // If searchClient allocates memory, remember to delete client;
                }
                else
                {
                    cout << "Client not found!\n";
                }
                break;
            }
            case 10: // Edit Employee Information
                editemployeeInfo(admin);
                break;

            case 11: // Edit Client Information
                cout << "Only employees can edit client information. Please use employee login.\n";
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

    static void editemployeeInfo(Admin *admin)
    {
        int employeeId;
        cout << "Enter Employee ID to edit: ";
        cin >> employeeId;

        Employee *employee = admin->searchEmployee(employeeId); // use Employee’s searchClient to search for the client id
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

            cout << "employee info updated successfully!\n";
        }
        else
        {
            cout << "employee not found!\n";
        }
    }

    static void addEmployee(Admin *admin)
    {
        ofstream outFile("Admin.txt", ios::app);
        if (!outFile.is_open())
        {
            cout << "Error: Cannot open admin.txt!" << endl;
            return;
        }
        outFile << admin->toString() << endl;
        outFile.close();
        cout << "Employee added successfully!" << endl;
    }
};
