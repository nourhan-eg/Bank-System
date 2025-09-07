#ifndef PERSON_H
#define PERSON_H

#pragma once
#include <iostream>
#include <string>
using namespace std;

class Person {
protected:

    //Attributes
    int ID;
    string name;
    string password;

public:

    //Default Constructor
    Person() = default;
    
    //Para. Constructor
    Person(int ID, const string& name, string password)
    :ID(ID), name(name), password(password)
    {
    }

    //Destructor
    ~Person() = default;

    //Setters
    void set_ID(int ID) { this-> ID = ID; }
    void set_name(const string& name) { this-> name = name; }
    void set_password(const string& password) { this-> password = password; }

    //Getters
    int get_ID() { return ID; }
    const string& get_name() { return name; }
	const string& get_password() { return password; }

    //Methods
    string Display_info() {

	return "ID: " + to_string(ID)
		+ "\nName: " + name
		+ "\nPassword: " + password;
	}

};

#endif