#pragma once
#include "Employee.h"
#include "Client.h"
#include "Screens.h"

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
        cout << "(8) Back to Employee Menu\n";
        cout << "(9) Logout\n";
        cout << "=============================\n";
    }

    // Add new client method
    static void newClient(Employee* employee)
    {
        string name, password;
        double balance;

        cout << "Enter Client Name: ";
        cin >> name;
        Validation::validate_name(name);

        cout << "Enter Client Password: ";
        cin >> password;
        Validation::validate_password(password);

        cout << "Enter Initial Balance: ";
        cin >> balance;
        Validation::validate_balance(balance);

        int id = getNextClientId(); // Use the helper to get a unique ID
        Client newClient(id, name, password, balance);
        employee->addClient(newClient);

        cout << "Client added successfully!\n";
    }

    // login method
    static Employee* login(int id, string password)
    {
        for (Employee& employee : Employee::getAllEmployees())
        {
            if (employee.get_id() == id && employee.get_password() == password)
            {
                return &employee; // Return pointer to the found client
            }
        }
        return nullptr; // Return nullptr if no matching client is found
    }

    // edit client info method
    static void editClientInfo(Employee* employee)
    {
        int clientId;
        cout << "Enter Client ID to edit: ";
        cin >> clientId;

        Client* client = employee->searchClient(clientId); // use Employee’s searchClient to search for the client id
        if (client != nullptr)
        {
            string newName, newPassword;
            double newBalance;

            cout << "Editing client " << client->get_name() << endl;

            // Validate name
            cout << "Enter new name: ";
            cin >> newName;
            Validation::validate_name(newName);

            // Validate password
            cout << "Enter new password: ";
            cin >> newPassword;
            Validation::validate_password(newPassword);

            // Validate balance
            cout << "Enter new balance: ";
            cin >> newBalance;
            Validation::validate_balance(newBalance);

            // Update client
            client->set_name(newName);
            client->set_password(newPassword);
            client->set_balance(newBalance);

            cout << "Client info updated successfully! (•‿•)\n";
        }
        else
        {
            cout << "Client not found! (._.)\n";
        }
    }

    // Helper function to get the next available client ID
    static int getNextClientId() {
        int maxId = 0;
        // Assuming Employee::getAllEmployees() returns a vector of all employees
        for (const Employee& emp : Employee::getAllEmployees()) {
            for (const Client& client : emp.getAllClients()) { // Assuming getAllClients() returns vector<Client>
                if (client.get_id() > maxId) {
                    maxId = client.get_id();
                }
            }
        }
        return maxId + 1;
    }

    // Manages employee operations on client accounts
    static bool employeeOptions(Employee* employee)
    {
        while (true)
        {
            system("cls");
            printEmployeeMenu();

            cout << "Enter choice: ";
            int choice;
            cin >> choice;

            switch (choice)
            {
            case 1: // (1) Display Information
                cout << "\n--- Employee Information ---\n";
                cout << employee->Display_info() << endl;
                system("pause");
                break;

            case 2: // (2) Check Salary
                cout << "\n--- Employee Salary ---\n";
                cout << "Salary = " << employee->get_Salary() << endl;
                system("pause");
                break;

            case 3: // (3) Edit Password
            {
                string newPassword{};
                cout << "Enter new password: ";
                getline(cin >> ws, newPassword); // Use getline to allow spaces in password
                Validation::validate_password(newPassword);
                employee->set_password(newPassword);
                cout << "Password updated successfully!\n";
                system("pause");
                break;
            }

            case 4: // (4) Add New Client
                newClient(employee);
                system("pause");
                break;

            case 5: // (5) List All Clients
                cout << "\n--- List of All Clients ---\n";
                employee->listClient();
                system("pause");
                break;

            case 6: // (6) Search For Client
            {
                int clientId;
                cout << "Enter Client ID to search: ";
                cin >> clientId;

                Client* client = employee->searchClient(clientId);
                if (client != nullptr)
                {
                    cout << "\n\\(^o^)/--- Client Found --- \\(^o^)/\n";
                    cout << client->Display_info() << endl;
                    delete client;
                }
                else
                    cout << "Client not found! (¬_¬)\n";
            }

            case 7: // (7) Edit Client Info
                editClientInfo(employee);
                system("pause");
                break;

            case 8: // (8) Back to Employee Menu
                return true;

            case 9: // (9) Logout
                Screens::logout();
                return false;

            default:
                Screens::invalid(choice);
                break;
            }
        }
        return true;
    }
};