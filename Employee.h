#pragma once
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "Person.h"
#include "Validation.h"
#include "Client.h"

using namespace std;

class Employee : public Person {
protected:
    double salary = 0.0;

private:
    static vector<Employee> allEmployees;

public:
    static vector<Employee>& getAllEmployees();
    static void setAllEmployees(const Employee& employee);

    Employee(int empId, const string& empName, const string& empPassword, double empSalary);

    void set_Salary(double empSalary);
    double get_Salary() const;

    void addClient(Client client);

    string Display_info() const;

    static Client* searchClient(int id);
    static void listClient();
    void editClient(int id, string clientName, string clientPassword, double balance);

    string toString() const;

    const vector<Client>& getAllClients() const {
        return Client::getAllClients();
    }
};
