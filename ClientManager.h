#pragma once
#include "Client.h"
#include "Employee.h"
#include "FilesHelper.h"
#include "Screens.h"

class ClientManager
{
public:
    // client menu
    static void printClientMenu()
    {
        cout << "\n--- Client Menu ---\n"
            << "1. Deposit\n"
            << "2. Withdraw\n"
            << "3. Transfer Amount To\n"
            << "4. Check Balance\n"
            << "5. Update Password\n"
            << "6. Display Information\n"
            << "7. Back to Login Menu\n"
            << "8. Log out\n"
            << "===================\n";
    }

    // options method
    static bool clientOptions(Client* client)
    {
        if (!client) return false;

        int choice;
        do
        {
            printClientMenu();
            choice = Validation::readInt("Enter your choice: ");

            switch (choice)
            {
            case 1:
            {
                double amount = Validation::readDouble("Enter amount to deposit: ");
                client->deposit(amount);
                FilesHelper::saveAllClients();
                break;
            }
            case 2:
            {
                double amount = Validation::readDouble("Enter amount to withdraw: ");
                client->withdraw(amount);
                FilesHelper::saveAllClients();
                break;
            }
            case 3:
            {
                int recipientId = Validation::readInt("Enter recipient client ID: ");
                Client* recipientClient = nullptr;
                for (Client& c : Client::getAllClients())
                {
                    if (c.get_id() == recipientId)
                    {
                        recipientClient = &c;
                        break;
                    }
                }
                if (recipientClient == nullptr)
                {
                    cout << "Recipient client not found!\n";
                    break;
                }
                if (recipientClient->get_id() == client->get_id())
                {
                    cout << "Cannot transfer to your own account!\n";
                    break;
                }
                double amount = Validation::readDouble("Enter amount to transfer: ");
                client->transferTo(amount, *recipientClient);
                FilesHelper::saveAllClients();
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
                FilesHelper::saveAllClients();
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
                break;
            }
        } while (true);
    }

    // login method
    static Client* login(int id, const string& password)
    {
        if (Client::getAllClients().empty())
        {
            FilesHelper::getClients();
        }
        for (Client& client : Client::getAllClients())
        {
            if (client.get_id() == id && client.get_password() == password)
            {
                cout << "\nLogin successful. Welcome, " << client.get_name() << "!\n";
                return &client;
            }
        }
        return nullptr;
    }

    // Update the password of any person (Client / Employee / Admin)
    static void updatePassword(Person* person)
    {
        if (!person) return;
        string newPassword = Validation::readToken("Enter new password: ");

        try
        {
            person->set_password(newPassword);
            cout << "Password updated successfully!\n";
        }
        catch (const invalid_argument& e)
        {
            cout << "Error: " << e.what() << "\n";
        }
    }
};
