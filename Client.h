#pragma once
#include <string>
#include <vector>
#include "Person.h"
#include "Validation.h"

class Client :public Person
{
private:
    //Attributes
	static vector<Client> allClients; // Static vector to hold all clients
    double balance;

public:
	static vector<Client>& getAllClients() { return allClients; }

	static void setAllClients(const Client& clients) 
    {
        allClients.push_back( clients); 
    }

    //para constructor
    Client(int id, const string& name, const string& password, double balance)
        :Person(id, name, password)
    {
        set_balance(balance);
    }

    //setters
    void set_balance(double balance)
    {
        Validation::validate_balance(balance);
        this->balance = balance;
    }

    //getters
    double get_balance()const
    {
        return balance;
    }

    //deposit method
    void deposit(double amount)
    {
        if (amount > 0) {
            balance += amount;
            cout << "Deposit successful, New balance: " << balance << " (‾◡◝)\n";

        }
        else
            cout << "Invalid deposit amount ( ˘︹˘ )\n";
    }

    //Withdraw Method

    void withdraw(double amount)
    {
        if (amount <= 0)
        {
            cout << "Invalid withdraw amount ( ˘︹˘ )\n";
            return;
        }

        if (amount > balance)
        {
            cout << "Insufficient balance to withdraw ¬_¬\n";
            return;
        }

        else
        {
            balance -= amount;
            Validation::validate_balance(balance);

            cout << "Withdrawn: " << amount
                << "\nNew balance: " << balance << "\n";

        }

    }

    //Transfer to Method

    void transferTo(double amount, Client& recipient)
    {
        if (amount <= 0)
        {
            cout << "Invalid transfer amount\n";
            return;
        }

        else if (amount > balance)
        {
            cout << "Insufficient balance to transfer ˘︹˘\n";
        }
        else
        {
            balance -= amount;
            Validation::validate_balance(balance);
            recipient.balance += amount;
            cout << "Transferred: " << amount << " to " << recipient.name
                << "\nYour new balance: " << balance << "\n";
        }

    }

    //Check Balance Method

    void checkBalance()const {

        cout << "Current Balance: " << balance << "\n";
    }

    // Display_info Method

    string Display_info() const {
        return "Client info:\n"
            + Person::Display_info()
            + "\nBalance: " + to_string(balance)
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