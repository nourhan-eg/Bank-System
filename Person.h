#ifndef PERSON_H
#define PERSON_H

#include <string>
#include "Validation.h"

class Person {
protected:

    //Attributes
    int id;
    std::string name;
    std::string password;

public:

    //Default Constructor
    Person() = default;
    
    //Para. Constructor
    Person(int id, const std::string& name, const std::string& password)
    {
        set_id(id);
        set_name(name);
        set_password(password);
    }

    //Destructor
    ~Person() = default;

    //Setters
    void set_id(int id) { this->id = id; }
    
    void set_name(const std::string& name)
    {
        Validation::validate_name(name);
        this-> name = name;
    }

    void set_password(const std::string& password) 
    { 
        Validation::validate_password(password);
        this-> password = password;
    }

    //Getters
    int get_id() const { return id; }
    const std::string& get_name() const { return name; }
	const std::string& get_password() const { return password; }

    //Methods
    std::string Display_info() const {
        return "ID: " + std::to_string(id) +
               "\nName: " + name +
               "\nPassword: " + std::string(password.size(), '*');  // password will be hashed :)
    }

};

#endif