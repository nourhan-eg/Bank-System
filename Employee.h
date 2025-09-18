#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#pragma once

#include "Person.h" 
#include "Validation.h"
#include <iostream> 
#include <string>
#include"FileManager.h"
using namespace std;


class Employee:public Person
{ 
private :
  // Attributes
  double salary;
  

public:
 // Parameterized Constructor
      Employee(int id, const string& name, const string& password, double salary) 
      : Person(id, name, password)
      {
       set_Salary(salary);
      }

 // Setters
 void set_Salary(double salary)
 {
     Validation::validate_salary(salary);
     this->salary = salary;
 }

 // Getters
 double get_Salary() {return salary;}

 // methods

 // add new clients
 void addClient(Client& client)
 {
    string clientData = client.toString();
    FileManager::addClient(clientData);
 }
 // search for client by id
 // list all clients
 // edit info of client

 // display client info
 string Display_info() {
    return  "Employee info \n"+ Person::Display_info() +
     "\nSalary : " + to_string(salary) + "\n";
 }


};

#endif