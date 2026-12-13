#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Person.h"
#include "Validation.h"

class Client : public Person
{
private:
    // Attributes
    static vector<Client> allClients; // Static vector to hold all clients
    double balance = 0.0;

public:
    static vector<Client>& getAllClients() { return allClients; }

    static void setAllClients(const Client& client)
    {
        allClients.push_back(client);
    }

    // Parameterized Constructor
    Client(int clientId, const string& clientName, const string& clientPassword, double clientBalance)
        : Person(clientId, clientName, clientPassword)
    {
        set_balance(clientBalance);
    }

    // Setters
    void set_balance(double clientBalance)
    {
        Validation::validate_balance(clientBalance);
        this->balance = clientBalance;
    }

    // Getters
    double get_balance() const
    {
        return balance;
    }

    // Deposit method
    void deposit(double amount)
    {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful, New balance: " << balance << " :)\n";
        }
        else {
            cout << "Invalid deposit amount :(\n";
        }
    }

    // Withdraw Method
    void withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid withdraw amount :(\n";
            return;
        }

        if (amount > balance)
        {
            cout << "Insufficient balance to withdraw :(\n";
            return;
        }

        if (balance - amount < 1500)
        {
            cout << "Cannot withdraw: minimum balance of $1500 must be maintained.\n";
            return;
        }

        balance -= amount;
        cout << "Withdrawn: " << amount
            << "\nNew balance: " << balance << "\n";
    }

    // Transfer to Method
    void transferTo(double amount, Client& recipient)
    {
        if (&recipient == this || recipient.id == this->id)
        {
            cout << "Cannot transfer to the same account!\n";
            return;
        }

        if (amount <= 0)
        {
            cout << "Invalid transfer amount :(\n";
            return;
        }

        if (amount > balance)
        {
            cout << "Insufficient balance to transfer :(\n";
            return;
        }

        if (balance - amount < 1500)
        {
            cout << "Cannot transfer: minimum balance of $1500 must be maintained.\n";
            return;
        }

        balance -= amount;
        recipient.balance += amount;
        cout << "Transferred: " << amount << " to " << recipient.name
            << "\nYour new balance: " << balance << "\n";
    }

    // Check Balance Method
    void checkBalance() const {
        cout << "Current Balance: " << balance << "\n";
    }

    // Display_info Method
    string Display_info() const {
        return "Client info:\n"
            + Person::Display_info()
            + "Balance: " + to_string(balance)
            + "\n";
    }

    string toString() const {
        return to_string(id)
            + "|"
            + name + "|"
            + password
            + "|"
            + to_string(balance);
    }
};
