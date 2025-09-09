#ifndef ADMIN_H
#define ADMIN_H
#include"Person.h"
#include<iostream>
#include <string>
#include"Validation.h"

#pragma once

class Admin : public Person
{
protected:

    //Attributes
    double salary;
    
public:

    //Default Constructor
    Admin() = default;

    //Destructor
    ~Admin() = default;

    //Para constructor
    Admin(int id, const string& name,const string& password,double salary)
    :Person(id,name,password),salary(salary)
    {
    }

    //Setter
    void set_Salary(double salary) {this->salary = salary; }

};

#endif