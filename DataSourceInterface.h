#ifndef DATASOURCEINTERFACE_H
#define DATASOURCEINTERFACE_H

#pragma once

class DataSourceInterface
{
public:
    DataSourceInterface()=default;
    ~DataSourceInterface()=default;

    //abstracted methods
    virtual void addClient(const Client& client) const = 0;


};

#endif