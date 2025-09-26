#ifndef ADMIN_H
#define ADMIN_H

#include <string>
#include <iostream>
#include <vector>
#include <fstream>
#include "Person.h"
#include "Employee.h"
#include "Client.h"
#include "Validation.h"
#include "MyParser.h"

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
    //add client method 
    static void addClient(Client& client) 
    {
        ofstream outFile("Clients.txt", ios::app);

        if (!outFile.is_open())
       {
           cout << "Error: Cannot open Clients.txt !!" << endl;
           return;
       }

    outFile << client.toString() << endl;
    outFile.close();
    cout << "Client added successfully !" << endl;
    } 

    //search client method 
     Client* searchClient(int id)
     {
        ifstream file("Clients.txt");
        string line;
        if (!file.is_open()) return nullptr;
        while (getline(file, line)) {
            if (line.empty()) continue;
            
            Client cl = MyParser::parseToClient(line);
            if (cl.get_id() == id) {
                file.close();
                return new Client(cl);
            }
        }
        file.close();
        cout << "Client with ID " << id << " not found !!\n";
        return nullptr;
     }

    // edit client method 
    void editClient(int id, const string& name, const string& password, double balance) {
    ifstream inFile("Clients.txt");
    if (!inFile.is_open()) 
    {
        cout << "Error: Cannot open Clients.txt !!" << endl;
        return;
    }

    vector<string> lines;
    string line;
    bool found = false;

    // Read all clients
    while (getline(inFile, line)) {
        if (line.empty()) continue;

        Client client = MyParser::parseToClient(line);

        if (client.get_id() == id) {
           
            client.set_name(name);
            client.set_password(password);
            client.set_balance(balance);

            line = client.toString();
            found = true;
        }

        lines.push_back(line);
    }

    inFile.close();

    if (!found) {
        cout << "Client with ID " << id << " not found !!" << endl;
        return;
    }

    // Rewrite file with updated data
    ofstream outFile("Clients.txt", ios::trunc);
    if (!outFile.is_open()) {
        cout << "Error: Cannot write to Clients.txt !!" << endl;
        return;
    }

    for (const string& l : lines) {
        outFile << l << '\n';
    }
    outFile.close();

    cout << "Client with ID " << id << " updated successfully !\n";

    }


    //show all clients in Clients.txt
    void listClient(){

        ifstream inFile("Clients.txt");

        if(!inFile.is_open()){

            cout << "Error: can not open Clients.txt !!" << endl;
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

    //add employee
    static void addEmployee(const Employee& employee) {
        const string filename = "Employee.txt";
       ofstream outFile(filename, ios::app); // append mode cus we went to add a new employee.
       if (!outFile.is_open()) {
        cout << "Error: Cannot open Employee.txt !!" << endl;
        return;
       }

      // use toString() 
      outFile << employee.toString() << endl;

      outFile.close();
      cout << "Employee added successfully !" << endl;
    }

    // search for an employee with id
    static Employee* searchEmployee(int id)
    {
        ifstream file("Employee.txt");
        string line;

        // get tf out case
        if(!file.is_open()) 
        {
            cout << "Error: Cannot open Employee.txt !!\n";
            return nullptr;
        }


        while(getline(file, line))
        {
            if(line.empty()) continue;
            
            Employee e = MyParser::parseToEmployee(line);
            if(e.get_id() == id)
            {
                file.close();
                // return new e obj(return type is ptr)
                return new Employee(e);
            }
        }

        file.close();
        cout << "Employee with ID " << id << " not found !!\n";
        return nullptr;
    }

    //edit employee method 
    void editEmployee(int id, const string& name, const string& password, double salary) {
        ifstream inFile("Employee.txt");
        if (!inFile.is_open()) {
            cout << "Error: Cannot open Employee.txt !!" << endl;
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
        cout << "Employee with ID " << id << " not found !!" << endl;
        return;
    }

    // Rewrite file with updated data
    ofstream outFile("Employee.txt", ios::trunc);
    if (!outFile.is_open()) {

        cout << "Error: Cannot write to Employee.txt !!" << endl;
        return;
    }
    
    for (const string& l : lines) {
        outFile << l << '\n';
    }

        cout << "Employee with ID " << id << " updated successfully !\n";

    }
    //list employee method 
    void listEmployee()
    {
        ifstream inFile("Employee.txt");
        if (!inFile.is_open()) {
            cout << "Error: can not open Employee.txt !!" << endl;
            return;
        }
        cout << "--- Employees List ---" << endl;
        string line;

        while (getline(inFile, line)) {
            if (line.empty()) continue;
            Employee employee = MyParser::parseToEmployee(line);
            cout << employee.Display_info() << endl;
        }

        inFile.close();
        cout << "-------------------------" << endl;
    }
    
    string toString() const {

    return to_string(id) 
        + "|"
            + name + "|" 
                + password 
                    + "|" 
                        + to_string(salary);
    
    }

    string Display_info() {

	return  "Admin info \n"+Person::Display_info()  
		+ "\nSalary: " 
            + to_string(salary) 
                + "\n";
	}
 

};

#endif