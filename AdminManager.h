#pragma once
#include "Admin.h"
#include "Client.h"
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

<<<<<<< HEAD
        do {
            // Display the admin menu
            AdminMenu();
            cout << "\nPlease Choose an Option...\n";
            cin >> option;
            system("cls");

            switch (option) {
            case 1:
            { // Display Information
                admin->Display_info();
=======
    do {
        AdminMenu(); 
        cout << "\nPlease Choose an Option...\n";
        cin >> option;
        system("cls");

        switch (option) {
            case 1: // Display Information
                cout << admin->Display_info() << endl;
>>>>>>> f26ebef8a68021d224cecd5a3e87d7fe1a45bb72
                break;
            }

<<<<<<< HEAD
            case 2:
            {// Check Salary
                admin->get_Salary();
=======
            case 2: // Check Salary
                cout << "Salary = " << admin->get_Salary() << endl;
>>>>>>> f26ebef8a68021d224cecd5a3e87d7fe1a45bb72
                break;
            }

            case 3:
            {// Edit Password
                ClientManager::updatePassword(admin);
<<<<<<< HEAD
                break;
            }
            // Add New Employee
            case 4:
            {
                Admin::addEmployee(admin);
=======
                FileManager::updateAdmin();
                break;

            case 4: // Add New Employee
                Admin::addEmployee(*admin);
>>>>>>> f26ebef8a68021d224cecd5a3e87d7fe1a45bb72
                break;
            }
            // Add New Client
            case 5:
            {
                EmployeeManager::newClient(admin);
                break;
            }

            case 6: // List All Employees
<<<<<<< HEAD
                Admin::listEmployee();
=======
                admin->listEmployee();
>>>>>>> f26ebef8a68021d224cecd5a3e87d7fe1a45bb72
                break;

            case 7:
            {// List All Clients
                Employee::listClient();
                break;
            }

<<<<<<< HEAD
            case 8:
            {// Search for an Employee
                int id;
                cout << "enter employee id : ";
                cin >> id;
                Admin::searchEmployee(id);
=======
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
>>>>>>> f26ebef8a68021d224cecd5a3e87d7fe1a45bb72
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

<<<<<<< HEAD
            // Edit Employee Information
            case 10:
            {
                cout << "enter employee id";
                editemployeeInfo(admin);
=======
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
>>>>>>> f26ebef8a68021d224cecd5a3e87d7fe1a45bb72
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
<<<<<<< HEAD
        else
        {
            cout << "employee not found! (._.)\n";
        }
    }
=======

        cout << "\nDo you Want Another Operation? (Y/N)\n";
        cin >> flag;
        system("cls");

    } while (flag == 'y' || flag == 'Y');

    return true;
}



>>>>>>> f26ebef8a68021d224cecd5a3e87d7fe1a45bb72

};
