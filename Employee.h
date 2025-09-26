#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <vector>
#include <fstream>
#include "Person.h" 
#include "Validation.h"
#include <iostream> 
#include <string>
#include"MyParser.h"
#include "FileManager.h"
#include "Client.h"
using namespace std;


class Employee :public Person
{
private:
    // Attributes
    double salary;

public:
    // Parameterized Constructor
    Employee(int id, const string& name, const string& password, double salary)
        : Person(id, name, password)
    {
        set_Salary(salary);
    }

    // Setters
    void set_Salary(double salary)
    {
        Validation::validate_salary(salary);
        this->salary = salary;
    }

    // Getters
    double get_Salary() { return salary; }

    // methods

    // add new clients
    static void addClient(const Client& client)
    {
        fstream clientsFile("Clients.txt", ios::app);
        if (clientsFile.is_open()) {
            clientsFile << client.toString() << "\n";
            cout << "Client saved successfully !\n";
            clientsFile.close();
        }
        else {
            cout << "Error: could not open Clients.txt !!\n";
        }
    }

    // Convert employee data into a single line string for saving in Employee.txt
    string toString() const {
        return to_string(id) + "|" + name + "|" + password + "|" + to_string(salary);
    }

    // display client info
    string Display_info() {
        return  "Employee info \n" + Person::Display_info()
            + "\nSalary : " + to_string(salary) + "\n";
    }


    // search for client by id
    static Client* searchClient(int id) {
        ifstream file("Clients.txt");
        string line;

        if (!file.is_open()) {
            cerr << "Error: could not open Clients.txt\n";
            return nullptr;
        }

        while (getline(file, line)) {
            if (line.empty()) continue;
            Client client = MyParser::parseToClient(line);

            if (client.get_id() == id) {
                file.close();
                return new Client(client);
            }
        }

        file.close();
        return nullptr;
    }

    //list clients

    void listClient() {
        ifstream file("Clients.txt");
        string line;

        if (!file.is_open()) {
            cout << "Error: could not open Clients.txt\n";
            return;
        }

        bool empty = true;
        while (getline(file, line)) {
            if (line.empty()) continue;

            Client client = MyParser::parseToClient(line);
            cout << client.Display_info() << "\n";  
            empty = false;
        }

        if (empty) {
            cout << "No clients found in the system.\n";
        }

        file.close();
    }

    // edit client info
    void editClient(int id, string name, string password, double balance) {
        ifstream infile("Clients.txt");
        vector<Client> client;
        string line;

        if (!infile.is_open()) {

            cerr << "Error: could not open Clients.txt\n";
            return;
        }

        // read all clients
        while (getline(infile, line)) {

            if (line.empty()) continue;
            client.push_back(MyParser::parseToClient(line));

        }

        infile.close();

        // search and update
        bool found = false;
        for (auto& client : client) {
            if (client.get_id() == id) {
                client.set_name(name);
                client.set_password(password);
                client.set_balance(balance);
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "Client with ID " << id << " not found.\n";
            return;
        }

        // rewrite file
        ofstream outfile("Clients.txt", ios::trunc);
        for (auto& client : client) {
            outfile << client.toString() << "\n";
        }
        outfile.close();

        cout << "Client info updated successfully.\n";
    }

};
#endif