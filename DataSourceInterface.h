#ifndef DATASOURCEINTERFACE_H
#define DATASOURCEINTERFACE_H

#pragma once
// Forward declarations 
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
class DataSourceInterface
{
public:
    DataSourceInterface() = default;
     virtual ~DataSourceInterface() = default; // virtual destructor

    //abstracted methods

    //add methods
    virtual void addClient(const Client& client) = 0;
    virtual void addAdmin(const Admin& admin) const=0;
    virtual void addEmployee(const Employee& employee) = 0;
    //get methods
    virtual void getAllClients() const = 0;
    virtual void getAllEmployees() const = 0;
    virtual void getAllAdmins() =0;
    //remove methods
    virtual void removeAllClients() = 0;
    virtual void removeAllEmployees() const = 0;
    virtual  void removeAllAdmins() const=0;
};


#endif