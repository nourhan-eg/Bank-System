#pragma once
#include "Client.h"
#include "Employee.h"
#include "Screens.h"

class ClientManager
{
private:
	// Make constructor and destructor private since all methods are static
	ClientManager() {}
	~ClientManager() {}

public:
	// Prevent copying
	ClientManager(const ClientManager&) = delete;
	ClientManager& operator=(const ClientManager&) = delete;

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

	//options methods
	static bool clientOptions(Client* client)
	{
		int choice;

		do
		{
			cout << "Client Menu :\n"
				"1-> Deposit\n"
				"2-> Withdraw\n"
				"3-> Transfer To\n"
				"4-> Check Balance\n"
				"5-> Exit\n"
				"Enter your choice: ";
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
					cout << "Recipient client not found.\n";
					break;
				}
				int amount;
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
				return false;
			default:
				Screens::invalid(choice);
			}
		}
		while (true);
		return true; // Add return statement even though it's unreachable
	}
};

