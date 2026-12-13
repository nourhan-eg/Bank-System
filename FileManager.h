#pragma once
#include "DataSourceInterface.h"
#include "FilesHelper.h"
using namespace std;

class FileManager : public DataSourceInterface
{
public:
    // add client method
    void addClient(Client client) override
    {
        FilesHelper::saveClient(client);
    }

    // Add new employee
    void addEmployee(Employee employee) override
    {
        FilesHelper::saveEmployee(employee);
    }

    // Add admin method
    void addAdmin(Admin admin) override
    {
        FilesHelper::saveAdmin(admin);
    }

    // get methods
    void getAllClients() override
    {
        FilesHelper::getClients();
    }

    void getAllEmployees() override
    {
        FilesHelper::getEmployees();
    }

    void getAllAdmins() override
    {
        FilesHelper::getAdmins();
    }

    // remove/empty clients file
    void removeAllClients() override
    {
        FilesHelper::clearFile("Clients.txt", "ClientsLastId.txt");
        Client::getAllClients().clear();
    }

    // remove/empty employees file
    void removeAllEmployees() override
    {
        FilesHelper::clearFile("Employee.txt", "LastEmployeeId.txt");
        Employee::getAllEmployees().clear();
    }

    // remove/empty admins file
    void removeAllAdmins() override
    {
        FilesHelper::clearFile("Admin.txt", "LastAdminId.txt");
        Admin::getAllAdmins().clear();
    }

    void getAllData()
    {
        getAllAdmins();
        getAllClients();
        getAllEmployees();
    }
};
