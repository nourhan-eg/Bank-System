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
        cout << "(1) Add Client\n";
        cout << "(2) Search For Client\n";
        cout << "(3) List All Clients\n";
        cout << "(4) Edit Client Info\n";
        cout << "(5) Display My Info\n";
        cout << "(6) Back to Employee Menu\n";
        cout << "(7) Logout\n";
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

        Client newClient(name, password, balance);
        employee->addClient(newClient);

        cout << "Client added successfully!\n";
    }  

	// login method
	static Employee* login(int id, string password)
	{
		for (Employee &employee : Employee::getAllEmployees())
		{
			if (employee.get_id() == id && employee.get_password() == password)
			{
				return &employee; // Return pointer to the found client
			}
		}
		return nullptr; // Return nullptr if no matching client is found
	}

  // edit client info method
  static void editClientInfo(Employee* employee) {
    int clientId;
    cout << "Enter Client ID to edit: ";
    cin >> clientId;

    Client* client = employee->searchClient(clientId); // use Employee’s searchClient to search for the client id
    if (client != nullptr) {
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

        cout << "Client info updated successfully!\n";
    }
    else {
        cout << "Client not found!\n";
    }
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
            case 1:
                newClient(employee);
                system("pause");
                break;

            case 2:
                searchForClient(employee);
                system("pause");
                break;

            case 3:
                listAllClients(employee);
                system("pause");
                break;

            case 4:
                editClientInfo(employee);
                system("pause");
                break;

            case 5:
                cout << employee->Display_info() << endl;
                system("pause");
                break;

            case 6: // Back to employee menu
                return true;

            case 7: // Logout
                return false;

            default:
                Screens::invalid(choice);
            }
        }
        return true; 
    }
};