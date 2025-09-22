#ifndef ADMIN_H
#define ADMIN_H
#include <iostream>
#include <fstream>
#include <string>
#include <vector>  
#include"Person.h"
#include "Employee.h"
#include"Validation.h"
#include "MyParser.h"

#pragma once

class Admin : public Person
{
private:
    //Attributes
    double salary;
    
public:

    //Default Constructor
    Admin() = default;

    //Destructor
    ~Admin() = default;

    //Para constructor
    Admin(int id, const string& name,const string& password,double salary)
    :Person(id,name,password)
    {
        set_Salary(salary);
    }

    //Setter
    void set_Salary(double salary) {
        Validation::validate_salary(salary);
        this->salary = salary; 
    }

    //Getter
    double get_salary() {return salary;}

    //Methods


    // search for an employee with id
    Employee* searchEmployee(int id){
        ifstream file("Employee.txt");
        string line;

        // get tf out case
        if(!file.is_open()) return nullptr;


        while(getline(file, line))
        {
            if(line.empty()) continue;
            
            Employee emad = MyParser::parseToEmployee(line);
            if(emad.get_id() == id)
            {
                // return new emad obj(return type is ptr)
                return new Employee(emad);
            }
        }
        
        return nullptr;
    }

    //add employee

void addEmployee(Employee& employee) {
    ofstream outFile("Employee.txt", ios::app); // append mode cus we went to add a new employee.
    if (!outFile.is_open()) {
        cout << "Error: Cannot open Employee.txt" << endl;
        return;
    }

    outFile << employee.get_id() << " "
            << employee.get_name() << " "
            << employee.get_password() << " "
            << employee.get_Salary() << endl;

    outFile.close();
    cout << "Employee added successfully." << endl;
}

    
    //show all clients in Clients.txt
    void listClient(){

        ifstream inFile("Clients.txt");

        if(!inFile.is_open()){

            cout << "Error: can not open Clients.txt" << endl;
            return;

        }

        cout << "---- Clients List ----" << endl;


            int id;
            string name, password;
            double balance;

        while(inFile >> id >> name >> password >> balance){

            cout << "ID: " << id
                 << " | Name: " << name
                 << " | Password: " << password
                 << " | Balance: " << balance
                 << endl;
        }

        inFile.close();
        cout << "-------------------------" << endl;
    }

    //edit employee
    void editEmployee(int id, const string& name, const string& password, double salary) {
        ifstream inFile("Employee.txt");
        if (!inFile.is_open()) {
            cout << "Error: Cannot open Employee.txt" << endl;
            return;
        }

    vector<string> lines;
    string line;
    bool found = false;

    // Read all employees
    while (getline(inFile, line)) {

        if (line.empty()) continue;

        Employee employee = MyParser::parseToEmployee(line);

        if (employee.get_id() == id) {
            // Update with new values
            employee.set_name(name);
            employee.set_password(password);
            employee.set_Salary(salary);

            // Save updated record as string
            line = to_string(employee.get_id()) + " " + employee.get_name() + " " +
                   employee.get_password() + " " + to_string(employee.get_Salary());

            found = true;
        }
        lines.push_back(line);
    }
    inFile.close();

    if (!found) {
        cout << "Employee with ID " << id << " not found." << endl;
        return;
    }

    // Rewrite file with updated data
    ofstream outFile("Employee.txt", ios::trunc);
    if (!outFile.is_open()) {

        cout << "Error: Cannot write to Employee.txt" << endl;
        return;
    }
    
    for (const string& l : lines) {
        outFile << l << '\n';
    }

    cout << "Employee with ID " << id << " updated successfully." << endl;
}

    

    string Display_info() {

	return  "Admin info \n"+Person::Display_info()  
		+ "\nSalary: " + to_string(salary) + "\n";
	}
 

};

#endif