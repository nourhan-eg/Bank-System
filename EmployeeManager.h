#pragma once
#include "Employee.h"
#include "Client.h"
#include "Screens.h"

class EmployeeManager
{
public:
	
	// login method

	static Employee *login(int id, string password)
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

  static bool employeeOptions(Client *client)
  {
    while (true)
    {
      // Clear screen and display menu options
      system("cls");
      cout << "\n=== Employee Menu ===\n"
           << "1. View Client Info\n"    // Display client details
           << "2. Update Client Info\n"  // Modify client balance
           << "3. Transfer Money\n"      // Handle money transfers
           << "4. Check Balance\n"       // View current balance
           << "5. Return to Main Menu\n" // Exit to main menu
           << "====================\n";

      // Get user choice
      cout << "Enter choice: ";
      int choice;
      cin >> choice;

      switch (choice)
      {
      case 1: // View client information
        cout << client->Display_info() << endl;
        system("pause");
        break;

      case 2: // Update client balance
        cout << "Enter new balance: ";
        double balance;
        cin >> balance;
        client->set_balance(balance);
        cout << "Balance updated successfully!\n";
        system("pause");
        break;

      case 3: // Process money transfer
        cout << "Enter transfer amount: ";
        double amount;
        cin >> amount;


        // Check if client has sufficient funds
        if (client->get_balance() >= amount)
        {
          client->set_balance(client->get_balance() - amount);
          cout << "Transfer successful!\n";
        }

        else cout << "Insufficient funds!\n";
        
        system("pause");
        break;

      case 4: // Display current balance
        cout << "Current balance: " << client->get_balance() << endl;
        system("pause");
        break;

      case 5: // Return to main menu
        return false;

      default: // Handle invalid choices
        Screens::invalid(choice);
      }
    }
    return true; // This line is unreachable but kept for logical completeness
  }
};