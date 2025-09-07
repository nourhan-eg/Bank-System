#ifndef EMPLOYEE_H
#define EMPLOYEE_H
#pragma once

#include "Person.h" 
#include < iostream > 
#include < string > 
using namespace std;


class Employee:public Person
{ 
private :
  //attributes
   double salary ; 

public:
 //para constructor
 Employee(int id, string name, string password, double salary) 
 : Person(id, name, password), salary(salary) 
 {}
//set_salary
 void set_Salary(double salary) {

        this->salary = salary;

 }
 //get_salary
 double get_Salary() {
     return salary;
 }
 //display method
 string Display_info() {
     Person::Display_info()+
     "\nSalary : " << salary << endl;
 }


};

#endif