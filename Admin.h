#ifndef ADMIN_H
#define ADMIN_H
#include <iostream>
#include <fstream>
#include <string>
#include"Person.h"
#include "Employee.h"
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


    Employee* searchEmployee(int id){
        ifstream file("Employee.txt");
        string line;

        while(getline(file, line)){
            Employee emad = MyParser::parseToEmployee(line);
            if(emad.get_id() == id){
                return Employee(emad);
            }
            else return nullptr;
        }
    }








    string Display_info() {

	return  "Admin info \n"+Person::Display_info()  
		+ "\nSalary: " + to_string(salary) + "\n";
	}
 

};

#endif