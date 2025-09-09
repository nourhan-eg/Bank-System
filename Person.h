#ifndef PERSON_H
#define PERSON_H

#pragma once
#include <iostream>
#include <string>
#include "Validation.h"
using namespace std;

class Person {
protected:

    //Attributes
    int id;
    string name;
    string password;

public:

    //Default Constructor
    Person() = default;
    
    //Para. Constructor
    Person(int id, const string& name, const string& password)
    {
        set_id(id);
        set_name(name);
        set_password(password);

        // should initialize using class setters for more validation
        //set_name(name);
        //set_password(password);

    }

    //Destructor
    ~Person() = default;

    //Setters
    void set_id(int id) { this->id = id; }
    void set_name(const string& name) {
        Validation::validate_name(name);
        this-> name = name;
    }
    void set_password(const string& password) { 
        Validation::validate_password(password);
        this-> password = password;
    }

    //Getters
    int get_id() { return id; }
    const string& get_name() { return name; }
	const string& get_password() { return password; }

    //Methods
    string Display_info() {

	return "ID: " + to_string(id)
		+ "\nName: " + name
		+ "\nPassword: " + password + "\n";
	}

};

#endif