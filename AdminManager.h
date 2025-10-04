#pragma once
#include "windows.h"
#include "Admin.h"
#include "Client.h"
#include "Employee.h"
#include "ClientManager.h"
#include "EmployeeManager.h"
#include "FilesHelper.h"
#include <iostream>
class AdminManager
{
public:

    // login method (search in file directly)
    static Admin* login(int id, string password)
    {
        ifstream file("Admin.txt");

        if (!file.is_open()) {
            cout << "Error: cannot open Admin.txt\n";
            return nullptr;
        }

        string line;
        while (getline(file, line))
        {
            if (line.empty()) continue;

            Admin admin = MyParser::parseToAdmin(line);

            if (admin.get_id() == id && admin.get_password() == password)
            {
                cout << "\nLogin successful. Welcome, " << admin.get_name() << "!\n";
                file.close();
                return new Admin(admin);
            }
        }

        file.close();
        cout << "Invalid Admin credentials.\n";
        return nullptr;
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
    static bool adminOptions(Admin* admin)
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

                    // Save all admins to file
                    ofstream outFile("Admin.txt", ios::trunc);
                    for (const Admin& a : Admin::getAllAdmins()) {
                        outFile << a.toString() << endl;
                    }
                    outFile.close();

                    cout << "Password updated successfully!\n";
                }
                catch (const std::invalid_argument& e)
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

                // Check for duplicate ID
                bool exists = false;
                ifstream inFile("Employee.txt");
                string line;
                while (getline(inFile, line)) {
                    if (line.empty()) continue;
                    Employee emp = MyParser::parseToEmployee(line);
                    if (emp.get_id() == id) {
                        exists = true;
                        break;
                    }
                }
                inFile.close();

                if (exists) {
                    cout << "Error: Employee with ID " << id << " already exists!\n";
                    break;
                }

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
                    FilesHelper::saveEmployee(newEmp);
                   

                    
                }
                catch (const std::invalid_argument& e)
                {
                    cout << "Validation error: " << e.what() << endl;
                }
                break;
            }
            case 5: // Add New Client
            {
                int id;
                string name, password;
                double balance;
                cout << "Enter Client ID: ";
                cin >> id;

                // Check for duplicate ID
                bool exists = false;
                ifstream inFile("Clients.txt");
                string line;
                while (getline(inFile, line)) {
                    if (line.empty()) continue;
                    Client client = MyParser::parseToClient(line);
                    if (client.get_id() == id) {
                        exists = true;
                        break;
                    }
                }
                inFile.close();

                if (exists) {
                    cout << "Error: Client with ID " << id << " already exists!\n";
                    break;
                }

                cout << "Enter Client Name: ";
                cin >> name;
                try
                {
                    Validation::validate_name(name);
                    cout << "Enter Client Password: ";
                    cin >> password;
                    Validation::validate_password(password);
                    cout << "Enter Client Balance: ";
                    cin >> balance;
                    Validation::validate_balance(balance);
                    Client newClient(id, name, password, balance);

                    // Save to Clients.txt file
                    ofstream outFile("Clients.txt", ios::app);
                    outFile << newClient.toString() << endl;
                    outFile.close();

                    cout << "Client added successfully!\n";
                }
                catch (const std::invalid_argument& e)
                {
                    cout << "Validation error: " << e.what() << endl;
                }
                break;
            }
            case 6: // List All Employees
                admin->listEmployee();
                break;

            case 7: // List All Clients
            {
                Employee::listClient();
                break;
            }

            case 8: // Search for an Employee
            {
                int id;
                cout << "Enter employee ID: ";
                cin >> id;

                Employee* emp = Admin::searchEmployee(id);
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
                Client* client = Employee::searchClient(id);
                if (client)
                {
                    cout << client->Display_info() << endl;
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
            {
                int clientId;
                cout << "Enter Client ID to edit: ";
                cin >> clientId;

                Client* client = Employee::searchClient(clientId);
                if (client != nullptr)
                {
                    string newName, newPassword;
                    double newBalance;

                    cout << "Editing client " << client->get_name() << endl;

                    cout << "Enter new name: ";
                    cin >> newName;
                    Validation::validate_name(newName);

                    cout << "Enter new password: ";
                    cin >> newPassword;
                    Validation::validate_password(newPassword);

                    cout << "Enter new balance: ";
                    cin >> newBalance;
                    Validation::validate_balance(newBalance);

                    client->set_name(newName);
                    client->set_password(newPassword);
                    client->set_balance(newBalance);

                    // Save all clients to file
                    ofstream outFile("Clients.txt", ios::trunc);
                    for (const Client& c : Client::getAllClients()) {
                        outFile << c.toString() << endl;
                    }
                    outFile.close();

                    cout << "Client info updated successfully!\n";
                }
                else
                {
                    cout << "Client not found!\n";
                }
                break;
            }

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
        cout << "Enter Employee ID to edit: ";
        cin >> employeeId;

        Employee* employee = admin->searchEmployee(employeeId);
        if (employee != nullptr)
        {
            string newName, newPassword;
            double newSalary;

            cout << "Editing employee " << employee->get_name() << endl;

            cout << "Enter new name: ";
            cin >> newName;
            Validation::validate_name(newName);

            cout << "Enter new password: ";
            cin >> newPassword;
            Validation::validate_password(newPassword);

            cout << "Enter new salary: ";
            cin >> newSalary;
            Validation::validate_salary(newSalary);

            employee->set_name(newName);
            employee->set_password(newPassword);
            employee->set_Salary(newSalary);

            // Save all employees to file
            ofstream outFile("Employee.txt", ios::trunc);
            for (const Employee& e : Employee::getAllEmployees()) {
                outFile << e.toString() << endl;
            }
            outFile.close();

            cout << "Employee info updated successfully!\n";
        }
        else
        {
            cout << "Employee not found!\n";
        }
    }

    static void addEmployee(Admin* admin)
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
