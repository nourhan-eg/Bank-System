#pragma once

#include <fstream>
#include <iostream>
#include <string>
#include <vector>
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

    // Parameterized constructor
    Admin(int adminId, const string& adminName, const string& adminPassword, double adminSalary)
        : Employee(adminId, adminName, adminPassword, adminSalary) {
    }

    // add employee
    static void addEmployee(const Employee& employee);

    // search for employee
    static Employee* searchEmployee(int id);

    // edit employee
    void editEmployee(int id, const string& empName, const string& empPassword, double empSalary);

    // list employees
    void listEmployee();

    string toString() const {
        return to_string(id) + "|" + name + "|" + password + "|" + to_string(salary);
    }

    string Display_info() const {
        return "\nAdmin info:\n" + Employee::Display_info();
    }
};
