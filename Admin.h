#pragma once

#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include "Person.h"
#include "Employee.h"
#include "Client.h"
#include "Validation.h"

using namespace std;

class Admin : public Employee {
    static vector<Admin> allAdmins; // Static vector to hold all admins

public:
    static vector<Admin>& getAllAdmins() { return allAdmins; }

    static void setAllAdmins(const Admin& admin) {
        allAdmins.push_back(admin);
    }

    // Para constructor
    Admin(int id, const string& name, const string& password, double salary)
        : Employee(id, name, password, salary) {
    }

    // add employee
    static void addEmployee(const Employee& employee);

    // search for employee
    static Employee* searchEmployee(int id);

    // edit employee
    void editEmployee(int id, const string& name, const string& password, double salary);

    // list employees
    void listEmployee();

    string toString() const {
        return to_string(id) + "|" + name + "|" + password + "|" + to_string(salary);
    }

    string Display_info() const {
        return "\n\nAdmin info: \n" + Employee::Display_info();
    }
};
