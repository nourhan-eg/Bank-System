#ifndef ADMIN_H
#define ADMIN_H
#include"Person.h"
#include<iostream>
#include <string>
#include"Validation.h"

#pragma once

class Admin : public Person
{
private:
    //Attributes
    double salary;
    
public:

    //Default Constructor
    Admin() = default;

    //Destructor
    ~Admin() = default;

    //Para constructor
    Admin(int id, const string& name,const string& password,double salary)
    :Person(id,name,password)
    {
        set_Salary(salary);
    }

    //Setter
    void set_Salary(double salary) {
        Validation::validate_salary(salary);
        this->salary = salary; 
    }

    //Getter
    double get_salary() {return salary;}

    //Methods
    string Display_info() {

	return  "Admin info \n"+Person::Display_info()  
		+ "\nSalary: " + to_string(salary) + "\n";
	}
 

};

#endif