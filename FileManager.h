#pragma once
#include<iostream>
#include<fstream>
#include"DataSourceInterface.h"
#include "FilesHelper.h"
using namespace std;

class FileManager:public DataSourceInterface
{
public:

	//add client method
	static void addClient(string client_data)
	{
        fstream clientsFile("Clients.txt", ios::app);

        if (clientsFile.is_open())
        {
            clientsFile << client_data << endl;
            cout << "Client saved successfully" << endl;
            clientsFile.close();
        }
	}

    // get methods

    void getAllClients(){
        // I will make the simple choices
        // I hope it's the right ones
        // cus we already have a similar function that does the job
        // I need to learn how to program =(


        FilesHelper::getClients();
    }

    void getAllEmployees(){
        // I miss emad <3

        FilesHelper::getEmployees();
    }

    void getAllAdmins(){
        
        FilesHelper::getAdmins();

    }

    // Add new employee 
    void addEmployee(const Employee& employee) const override {

        fstream employeesFile("Employee.txt", ios::app);

        if (employeesFile.is_open()) {

            employeesFile << employee.toString() << "\n"; // save employee
            cout << "Employee saved successfully" << "\n";
            employeesFile.close();

        }
        else cerr << "Error: could not open Employee.txt" << endl;
        

    }

};


