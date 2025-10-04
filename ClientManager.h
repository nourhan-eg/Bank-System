#pragma once
#include "Client.h"
#include "Employee.h"
#include "Screens.h"
class ClientManager
{
public:
	
	 //client menu
	static void printClientMenu()
	{
		cout << "\n--- Client Menu ---\n"
			<< "1. Deposit\n"
			<< "2. Withdraw\n"
			<< "3. Transfer Amount To\n"
			<< "4. Check Balance\n"
			<< "5. Update Password\n"
			<< "6. Display Information\n"
			<< "7. Back to Client Menu \n"
			<< "8. Log out\n"
			<< "===================\n";
	}

	//options methods
	static bool clientOptions(Client* client)
	{
		int choice;

		do
		{
			printClientMenu(); // اومال انا عاملها ليه Dont repeat yourself 
			cout << "Enter your choice: ";
			cin >> choice;
			cin.ignore(); // Clear newline character from input buffer
			switch (choice)
			{
			case 1:
			{
				double amount;
				cout << "Enter amount to deposit: ";
				cin >> amount;
				client->deposit(amount);
				break;

			}
			case 2:
			{
				double amount;
				cout << "Enter amount to withdraw: ";
				cin >> amount;
				client->withdraw(amount);
				break;

			}

			case 3:
			{
				cout << "Enter recipient client ID: ";
				int recipientId;
				cin >> recipientId;
				//Employee::searchClient(recipientId);
				if (Employee::searchClient(recipientId) == nullptr) { // chech if the recipient client exists
					cout << "Recipient client not found (>_<)\n";
					break;
				}
				double amount;
				cout << "Enter amount to transfer: ";
				cin >> amount;
				Client* recipientClient = Employee::searchClient(recipientId);
				client->transferTo(amount, *recipientClient);
				break;
			}
			case 4:
			{
				client->checkBalance();
				break;
			}
			case 5:
			{
				updatePassword(client);
				break;
			}
			case 6:
			{
				cout << client->Display_info() << endl;
				break;
			}

			case 7:
				return true;

			case 8: 
			{
				Screens::logout();
				return false;
			}

			default:
				Screens::invalid(choice);
			}
		} while (true);
		return true; // Add return statement even though it's unreachable
	}

	// login method
	static Client* login(int id, string password)
	{
		for (Client& client : Client::getAllClients())
		{
			if (client.get_id() == id && client.get_password() == password) {
				return &client; // Return pointer to the found client
			}
		}
		return nullptr; // Return nullptr if no matching client is found
	}

	// Update the password of any person (Client / Employee / Admin)
	static void updatePassword(Person* person) {
		string newPassword;
		cout << "Enter new password: ";
		cin >> newPassword;

		try {
			person->set_password(newPassword);
			cout << "Password updated successfully \n";
		}
		catch (const invalid_argument& e) {
			cout << "Error: " << e.what() << "\n";
		}
	}

};

