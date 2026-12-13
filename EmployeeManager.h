#pragma once
#include "Employee.h"
#include "Client.h"
#include "Screens.h"
#include "FilesHelper.h"

class EmployeeManager
{
public:
    // print employee menu method
    static void printEmployeeMenu()
    {
        cout << "\n======= Employee Menu =======\n";
        cout << "(1) Display Information\n";
        cout << "(2) Check Salary\n";
        cout << "(3) Edit Password\n";
        cout << "(4) Add New Client\n";
        cout << "(5) List All Clients\n";
        cout << "(6) Search For Client\n";
        cout << "(7) Edit Client Info\n";
        cout << "(8) Back to Login Menu\n";
        cout << "(9) Logout\n";
        cout << "=============================\n";
    }

    // Add new client method
    static void newClient(Employee* employee)
    {
        (void)employee;
        string name = Validation::readName("Enter Client Name: ");
        string password = Validation::readPassword("Enter Client Password: ");
        double balance = Validation::readBalance("Enter Initial Balance: ");

        Client clientToSave(0, name, password, balance);
        int assignedId = FilesHelper::saveClient(clientToSave);

        cout << "Client added successfully! Assigned ID: " << assignedId << "\n";
    }

    // login method
    static Employee* login(int id, const string& password)
    {
        if (Employee::getAllEmployees().empty())
        {
            FilesHelper::getEmployees();
        }
        for (Employee& emp : Employee::getAllEmployees())
        {
            if (emp.get_id() == id && emp.get_password() == password)
            {
                cout << "\nLogin successful. Welcome, " << emp.get_name() << "!\n";
                return &emp;
            }
        }
        return nullptr;
    }

    // edit client info method
    static void editClientInfo(Employee* employee)
    {
        (void)employee;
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

    // Manages employee operations on client accounts
    static bool employeeOptions(Employee* employee)
    {
        if (!employee) return false;

        while (true)
        {
            system("cls");
            printEmployeeMenu();

            int choice = Validation::readInt("Enter choice: ");

            switch (choice)
            {
            case 1: // (1) Display Information
                cout << "\n--- Employee Information ---\n";
                cout << employee->Display_info() << endl;
                Screens::pauseScreen();
                break;

            case 2: // (2) Check Salary
                cout << "\n--- Employee Salary ---\n";
                cout << "Salary = " << employee->get_Salary() << endl;
                Screens::pauseScreen();
                break;

            case 3: // (3) Edit Password
            {
                string newPassword = Validation::readPassword("Enter new password: ");
                employee->set_password(newPassword);
                FilesHelper::saveAllEmployees();
                cout << "Password updated successfully!\n";
                Screens::pauseScreen();
                break;
            }

            case 4: // (4) Add New Client
                newClient(employee);
                Screens::pauseScreen();
                break;

            case 5: // (5) List All Clients
                cout << "\n--- List of All Clients ---\n";
                Employee::listClient();
                Screens::pauseScreen();
                break;

            case 6: // (6) Search For Client
            {
                int clientId = Validation::readInt("Enter Client ID to search: ");
                Client* client = Employee::searchClient(clientId);
                if (client != nullptr)
                {
                    cout << "\n--- Client Found ---\n";
                    cout << client->Display_info() << endl;
                    delete client;
                }
                else
                {
                    cout << "Client not found!\n";
                }
                Screens::pauseScreen();
                break;
            }

            case 7: // (7) Edit Client Info
                editClientInfo(employee);
                Screens::pauseScreen();
                break;

            case 8: // (8) Back to Login Menu
                return true;

            case 9: // (9) Logout
                Screens::logout();
                return false;

            default:
                Screens::invalid(choice);
                break;
            }
        }
    }

    // List all clients method
    static void listAllClients(Employee* employee)
    {
        (void)employee;
        if (Client::getAllClients().empty())
        {
            FilesHelper::getClients();
        }
        const auto& clients = Client::getAllClients();
        if (clients.empty())
        {
            cout << "No clients found!\n";
            return;
        }

        cout << "\n--- List of All Clients ---\n";
        for (const auto& client : clients)
        {
            cout << client.Display_info();
            cout << "---------------------------\n";
        }
    }

    // Search for client method
    static Client* searchClient(Employee* employee, int clientId)
    {
        (void)employee;
        if (Client::getAllClients().empty())
        {
            FilesHelper::getClients();
        }
        for (const auto& client : Client::getAllClients())
        {
            if (client.get_id() == clientId)
            {
                return new Client(client);
            }
        }
        cout << "Client not found!\n";
        return nullptr;
    }
};
