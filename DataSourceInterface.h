#ifndef DATASOURCEINTERFACE_H
#define DATASOURCEINTERFACE_H

#pragma once
#include "Admin.h"
#include "Employee.h"
#include "Client.h"

class DataSourceInterface
{
public:
    DataSourceInterface()=default;
    ~DataSourceInterface()=default;

    //abstracted methods
    virtual void addClient(const Client& client) const = 0;
    virtual void getAllClients() const = 0;
    virtual void removeAllClients() const = 0;

};

#endif