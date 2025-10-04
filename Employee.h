#pragma once
#include <string>
#include <vector>
#include <iostream>
#include <fstream>
#include "Person.h"
#include "Validation.h"
#include "Client.h"

using namespace std;

class Employee : public Person {
protected:
    double salary;

private:
    static vector<Employee> allEmployees;
    std::vector<Client> clients;

public:
    static vector<Employee>& getAllEmployees();
    static void setAllEmployees(const Employee& employee);

    Employee(int id, const string& name, const string& password, double salary);

    void set_Salary(double salary);
    double get_Salary() const;

    void addClient(Client client);

    string Display_info() const;

    static Client* searchClient(int id);

    
    static void listClient() {
        for (const Client& client : Client::getAllClients()) {
            cout << client.Display_info() << endl;
        }
    }
    void editClient(int id, string name, string password, double balance);

    string toString() const;

    // Assuming you have a member like: vector<Client> clients;
    const std::vector<Client>& getAllClients() const {
        return clients;
    }
};
