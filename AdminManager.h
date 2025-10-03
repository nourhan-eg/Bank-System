#pragma once
#include "Admin.h"
#include "Client.h"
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

	// Displays the employee management menu options
	static void printEmployeeMenu()
	{

		
		// First, it checks if there are any admins in the system
		// If there are admins, it calls the listEmployee() method on the first admin
		if (!Admin::getAllAdmins().empty()) {
			Admin::getAllAdmins()[0].listEmployee();
		}
		
		cout << "\nEmployee Management Options:\n";
		cout << "1. Add New Employee\n";
		cout << "2. List All Employees\n";
		cout << "3. Search for Employee\n";
		cout << "4. Edit Employee Info\n";
		cout << "5. Return to Main Menu\n";
	}

    // admin options  method
	static bool AdminOptions(Client* client)
    {
        if (!client) {
            cout << "No client selected!\n";
            return false;
        }

        int choice;
        do {
            cout << "\n--- Admin Options for Client ---\n";
            cout << "1. Display Client Info\n";
            cout << "2. Edit Client Balance\n";
            cout << "3. Return to Employee Menu\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                cout << "\nClient Info:\n";
                cout << "ID: " << client->get_id() << endl;
                cout << "Name: " << client->get_name() << endl;
                cout << "Balance: " << client->get_balance() << endl;
                break;

            case 2: {
                double newBalance;
                cout << "Enter new balance: ";
                cin >> newBalance;
                client->set_balance(newBalance);
                cout << "Balance updated successfully!\n";
                break;
            }

            case 3:
                cout << "Returning to Employee Menu...\n";
                return false;

            default:
                cout << "Invalid choice, please try again.\n";
            }

        } while (true);

        return true;
    }


};
