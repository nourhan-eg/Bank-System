#pragma once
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
    // login method
    static Admin* login(int id, const string& password)
    {
        if (Admin::getAllAdmins().empty())
        {
            FilesHelper::getAdmins();
        }
        for (Admin& admin : Admin::getAllAdmins())
        {
            if (admin.get_id() == id && admin.get_password() == password)
            {
                cout << "\nLogin successful. Welcome, " << admin.get_name() << "!\n";
                return &admin;
            }
        }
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
        cout << "(12) Back to Login Menu\n";
        cout << "(13) Logout\n";
        cout << "=============================\n";
    }

    // admin options method
    static bool adminOptions(Admin* admin)
    {
        if (!admin) return false;

        int option;
        string flag = "y";

        do
        {
            AdminMenu();
            option = Validation::readInt("\nPlease Choose an Option: ");

            switch (option)
            {
            case 1: // Display Information
                cout << admin->Display_info() << endl;
                break;

            case 2: // Check Salary
                cout << "Salary: " << admin->get_Salary() << endl;
                break;

            case 3: // Edit Password
            {
                string newPassword = Validation::readPassword("Enter new password: ");
                admin->set_password(newPassword);
                FilesHelper::saveAllAdmins();
                cout << "Password updated successfully!\n";
                break;
            }

            case 4: // Add New Employee
            {
                if (Employee::getAllEmployees().empty())
                {
                    FilesHelper::getEmployees();
                }

                int id = Validation::readInt("Enter Employee ID (or 0 for auto ID): ");
                if (id < 0)
                {
                    cout << "Error: Employee ID cannot be negative!\n";
                    break;
                }

                if (id > 0)
                {
                    bool exists = false;
                    for (const Employee& emp : Employee::getAllEmployees())
                    {
                        if (emp.get_id() == id)
                        {
                            exists = true;
                            break;
                        }
                    }
                    if (exists)
                    {
                        cout << "Error: Employee with ID " << id << " already exists!\n";
                        break;
                    }
                }

                string name = Validation::readName("Enter Employee Name: ");
                string password = Validation::readPassword("Enter Employee Password: ");
                double salary = Validation::readSalary("Enter Employee Salary: ");

                Employee newEmp(id, name, password, salary);
                int assignedId = FilesHelper::saveEmployee(newEmp);
                cout << "Employee added successfully! ID: " << assignedId << "\n";
                break;
            }

            case 5: // Add New Client
            {
                if (Client::getAllClients().empty())
                {
                    FilesHelper::getClients();
                }

                int id = Validation::readInt("Enter Client ID (or 0 for auto ID): ");
                if (id < 0)
                {
                    cout << "Error: Client ID cannot be negative!\n";
                    break;
                }

                if (id > 0)
                {
                    bool exists = false;
                    for (const Client& c : Client::getAllClients())
                    {
                        if (c.get_id() == id)
                        {
                            exists = true;
                            break;
                        }
                    }
                    if (exists)
                    {
                        cout << "Error: Client with ID " << id << " already exists!\n";
                        break;
                    }
                }

                string name = Validation::readName("Enter Client Name: ");
                string password = Validation::readPassword("Enter Client Password: ");
                double balance = Validation::readBalance("Enter Client Balance: ");

                Client newClient(id, name, password, balance);
                int assignedId = FilesHelper::saveClient(newClient);
                cout << "Client added successfully! ID: " << assignedId << "\n";
                break;
            }

            case 6: // List All Employees
                admin->listEmployee();
                break;

            case 7: // List All Clients
                Employee::listClient();
                break;

            case 8: // Search for an Employee
            {
                int id = Validation::readInt("Enter employee ID: ");
                Employee* emp = Admin::searchEmployee(id);
                if (emp)
                {
                    cout << emp->Display_info() << endl;
                    delete emp;
                }
                else
                {
                    cout << "Employee not found!\n";
                }
                break;
            }

            case 9: // Search for a Client
            {
                int id = Validation::readInt("Enter client ID: ");
                Client* client = Employee::searchClient(id);
                if (client)
                {
                    cout << client->Display_info() << endl;
                    delete client;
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
                editClientInfo(admin);
                break;

            case 12: // Back to Login Menu
                return true;

            case 13: // Logout
                Screens::logout();
                return false;

            default:
                cout << "\nPlease Enter a Number That Exists in the Menu!\n";
                break;
            }

            flag = Validation::readToken("\nDo you Want Another Operation? (Y/N): ");
            system("cls");
        } while (!flag.empty() && (flag[0] == 'y' || flag[0] == 'Y'));

        return true;
    }

    static void editemployeeInfo(Admin* admin)
    {
        (void)admin;
        if (Employee::getAllEmployees().empty())
        {
            FilesHelper::getEmployees();
        }

        int employeeId = Validation::readInt("Enter Employee ID to edit: ");
        Employee* target = nullptr;
        for (Employee& e : Employee::getAllEmployees())
        {
            if (e.get_id() == employeeId)
            {
                target = &e;
                break;
            }
        }

        if (target != nullptr)
        {
            cout << "Editing employee " << target->get_name() << endl;

            string newName = Validation::readName("Enter new name: ");
            string newPassword = Validation::readPassword("Enter new password: ");
            double newSalary = Validation::readSalary("Enter new salary: ");

            target->set_name(newName);
            target->set_password(newPassword);
            target->set_Salary(newSalary);

            FilesHelper::saveAllEmployees();
            cout << "Employee info updated successfully!\n";
        }
        else
        {
            cout << "Employee not found!\n";
        }
    }

    static void editClientInfo(Admin* admin)
    {
        (void)admin;
        if (Client::getAllClients().empty())
        {
            FilesHelper::getClients();
        }

        int clientId = Validation::readInt("Enter Client ID to edit: ");
        Client* target = nullptr;
        for (Client& c : Client::getAllClients())
        {
            if (c.get_id() == clientId)
            {
                target = &c;
                break;
            }
        }

        if (target != nullptr)
        {
            cout << "Editing client " << target->get_name() << endl;

            string newName = Validation::readName("Enter new name: ");
            string newPassword = Validation::readPassword("Enter new password: ");
            double newBalance = Validation::readBalance("Enter new balance: ");

            target->set_name(newName);
            target->set_password(newPassword);
            target->set_balance(newBalance);

            FilesHelper::saveAllClients();
            cout << "Client info updated successfully!\n";
        }
        else
        {
            cout << "Client not found!\n";
        }
    }
};
