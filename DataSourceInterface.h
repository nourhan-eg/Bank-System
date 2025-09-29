#pragma once
#include "Client.h"
#include "Employee.h"
#include "Admin.h"

class DataSourceInterface
{
public:
    //abstracted methods

    //add methods
    virtual void addClient( Client client) = 0;
    virtual void addAdmin(Admin admin) = 0;
    virtual void addEmployee( Employee employee) = 0;
    //get methods
    virtual void getAllClients() = 0;
    virtual void getAllEmployees()  = 0;
    virtual void getAllAdmins() = 0;
    //remove methods
    virtual void removeAllClients() = 0;
    virtual void removeAllEmployees() = 0;
    virtual  void removeAllAdmins() = 0;
};