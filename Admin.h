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
<<<<<<< HEAD
            if(emad.get_id() == id){

                file.close();
=======
            if(emad.get_id() == id)
            {
                // return new emad obj(return type is ptr)
>>>>>>> 465daab2cc74a4a02a0f9fdbccc05451679135fb
                return new Employee(emad);
            }
        }

        cout << "Employee with ID " << id << " not found.\n";
        return nullptr;
    }

    //add employee

void addEmployee(Employee& employee) {
    ofstream outFile("Employee.txt", ios::app); // append mode cus we went to add a new employee.
    if (!outFile.is_open()) {
        cout << "Error: Cannot open Employee.txt" << endl;
        return;
    }

    // use toString() 
    outFile << employee.toString() << endl;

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

        cout << "--- Clients List ---" << endl;

            string line;
    
        while (getline(inFile, line)) {

        if (line.empty()) continue;

        Client client = MyParser::parseToClient(line);
        cout << client.Display_info() << endl;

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
            line = employee.toString();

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

    cout << "Employee with ID " << id << " updated successfully."
        <<endl
            << "✅ Thank you! The employee record has been updated." << endl;
}

    
    string toString() const {

    return to_string(id) 
        + "|"
            + name + "|" 
                + password 
                    + "|" 
                        + to_string(salary);
    
    }

    string Display_info() const {

	return  "Admin info \n"+Person::Display_info()  
		+ "\nSalary: " 
            + to_string(salary) 
                + "\n";
	}
 

};

#endif