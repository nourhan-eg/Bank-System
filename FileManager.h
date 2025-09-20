#pragma once
#include<iostream>
#include<fstream>
#include"DataSourceInterface.h"
#include "FilesHelper.h"
using namespace std;

class FileManager :public DataSourceInterface
{
private:

    //clear files method
    static void clearFile(const string& fileName) {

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
    static void addClient(const Client& client)
    {
        fstream clientsFile("Clients.txt", ios::app);
        if (clientsFile.is_open()) {
            clientsFile << client.toString() << "\n";
            cout << "Client saved successfully\n";
            clientsFile.close();
        }
        else {
            cout << "Error: could not open Clients.txt\n";
        }
    }

    // Add admin method

    void addAdmin(const Admin& admin) override
    {
        fstream adminsFile("Admins.txt", ios::app);

        if (adminsFile.is_open()) {
            adminsFile << admin.toString() << "\n"; 
            cout << "Admin saved successfully" << "\n";
            adminsFile.close();

            FilesHelper::saveLastId("LastAdminId.txt", admin.getId());
        }
        else {
            cout << "Error: could not open Admins.txt" << endl;
        }
    }

    // get methods

    void getAllClients() {
        // I will make the simple choices
        // I hope it's the right ones
        // cus we already have a similar function that does the job
        // I need to learn how to program =(


        //FilesHelper::getClients();
    }

    void getAllEmployees() {
        // I miss emad <3

        FilesHelper::getEmployees();
    }

    void getAllAdmins() {

        FilesHelper::getAdmins();

    }

    // Add new employee 
    void addEmployee(const Employee& employee) 
    {

        fstream employeesFile("Employee.txt", ios::app);

        if (employeesFile.is_open()) {

            employeesFile << employee.toString() << "\n"; // save employee
            cout << "Employee saved successfully" << "\n";
            employeesFile.close();

        }
        else cerr << "Error: could not open Employee.txt" << endl;


    }

    //remove/empty clients file
    static void removeAllClients(const string& clientsFile) {

        clearFile(clientsFile);
    }

    //remove/empty employees file
    static void removeAllEmployees(const string& employeesFile) {

        clearFile(employeesFile);
    }

    //remove/empty admins file
    static void removeAllAdmins(const string& adminsFile) {

        clearFile(adminsFile);
    }

};
