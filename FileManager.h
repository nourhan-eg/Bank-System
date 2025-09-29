#pragma once
#include "DataSourceInterface.h"
#include "FilesHelper.h"
using namespace std;

class FileManager :public DataSourceInterface
{

public:

    //add client method
    void addClient(Client client)
    {
		FilesHelper::saveClient(client);
    }

    // Add new employee 
    void addEmployee( Employee employee)
    {

		FilesHelper::saveEmployee("EmployeeData.txt","LastEmployeeId", employee);

    }

    // Add admin method
     void addAdmin( Admin admin)
    {
         FilesHelper::saveEmployee("AdminData.txt", "LastAdminId", admin);
    }

    // get methods
    void getAllClients() {
        FilesHelper::getClients();
    }

    void getAllEmployees() {
       
        FilesHelper::getEmployees();
    }

    void getAllAdmins() override {
        FilesHelper::getAdmins();
    }

    //remove/empty clients file
    void removeAllClients()  {
        FilesHelper::clearFile("ClientsData.txt","ClientLastID");
    }

    //remove/empty employees file
    void removeAllEmployees() {
        FilesHelper::clearFile("EmployeeData.txt", "LastEmployeeId");
    }

    //remove/empty admins file
    void removeAllAdmins()
    {
        FilesHelper::clearFile("AdminData.txt", "LastAdminId");
    }

    void getAllData()
    {
        getAllAdmins();
        getAllClients();
        getAllEmployees();
	}

};
