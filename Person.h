#pragma once

#include <string>
#include "Validation.h"

class Person {
protected:
    // Attributes
    int id = 0;
    string name;
    string password;

public:
    // Default Constructor
    Person() = default;

    // Parameterized Constructor
    Person(int personId, const string& personName, const string& personPassword)
    {
        set_id(personId);
        set_name(personName);
        set_password(personPassword);
    }

    // Virtual Destructor
    virtual ~Person() = default;

    // Setters
    void set_id(int personId) { this->id = personId; }

    void set_name(const string& personName)
    {
        Validation::validate_name(personName);
        this->name = personName;
    }

    void set_password(const string& personPassword)
    {
        Validation::validate_password(personPassword);
        this->password = personPassword;
    }

    // Getters
    int get_id() const { return id; }
    const string& get_name() const { return name; }
    const string& get_password() const { return password; }

    // Methods
    string Display_info() const {
        return "ID: " + to_string(id) +
            "\nName: " + name +
            "\nPassword: " + string(password.size(), '*') +
            "\n";
    }
};
