#include <iostream>
#include <fstream>
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include "DataSourceInterface.h"
#include "FilesHelper.h"
using namespace std;

class FileManager :public DataSourceInterface
{
private:

    //clear files method
     void clearFile(const string& fileName) const {

        // open file using truncate (trunc) to delete all the previous contents if the file exist,
        // if the file doesn't exist it will create a new empty file

        ofstream file(fileName, ios::trunc);

        if (!file.is_open()) {

            cout << "Error: can not open! " << fileName << endl;

        }

        file.close();
    }

public:

    //add client method
    void addClient(const Client& client) override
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
    
    // Add new employee 
    void addEmployee(const Employee& employee) override 
    {

        fstream employeesFile("Employee.txt", ios::app);

        if (employeesFile.is_open()) {

            employeesFile << employee.toString() << "\n"; // save employee
            cout << "Employee saved successfully" << "\n";
            employeesFile.close();

        }
        else cerr << "Error: could not open Employee.txt" << endl;


    }

    // Add admin method
    void addAdmin(const Admin& admin) override
    {
        fstream adminsFile("Admins.txt", ios::app);

        if (adminsFile.is_open()) {
            adminsFile << admin.toString() << "\n"; 
            cout << "Admin saved successfully" << "\n";
            adminsFile.close();

            FilesHelper::saveLastId("LastAdminId.txt", admin.get_id());
        }
        else {
            cout << "Error: could not open Admins.txt" << endl;
        }
    }

    // get methods
    void getAllClients() const override {
        FilesHelper::getClients();
    }

    void getAllEmployees() const override {
        // I miss emad <3
        FilesHelper::getEmployees();
    }

    void getAllAdmins() override {
        FilesHelper::getAdmins();
    }
    
    //remove/empty clients file
     void removeAllClients() override {
        clearFile("Clients.txt");
    }

    //remove/empty employees file
     void removeAllEmployees() const override {
        clearFile("Employee.txt");
    }

    //remove/empty admins file
     void removeAllAdmins() const override {
        clearFile("Admins.txt");
    }

};
