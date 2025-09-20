#ifndef DATASOURCEINTERFACE_H
#define DATASOURCEINTERFACE_H

#pragma once
#include "Admin.h"
#include "Employee.h"
#include "Client.h"

class DataSourceInterface
{
public:
    DataSourceInterface() = default;
    ~DataSourceInterface() = default;

    //abstracted methods
    virtual void addClient(const Client& client) = 0;
    virtual void getAllClients() const = 0;
    virtual void removeAllClients() = 0;
    virtual void getAllEmployees() =0;
    virtual void getAllAdmins() =0;

    // Employee methods
    virtual void addEmployee(const Employee& employee) = 0;
    virtual void getAllEmployees() const = 0;
    virtual void removeAllEmployees() const = 0;

};


#endif