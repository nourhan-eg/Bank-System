#ifndef VALIDATION_H
#define VALIDATION_H

#include <string>
#include <stdexcept>
#include <iostream>
using namespace std;

#pragma once

class Validation
{
public:
    //fuction to check if all char in string is alpha
    static bool is_alpha(const string& str){
        //for each 
        for(char c : str){
            if(!(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z'))
            return false;
        }
        return true;
    }

    static void validate_name(const string& name){
        if(!is_alpha(name) || name.size() < 5 || name.size() > 20)
            throw invalid_argument("Name must be 5-20 characters length");
            // return;
    }

    static void validate_password(const string& password) {
        if(password.size() < 8 || password.size() > 20)
            throw invalid_argument("Password must be 8-20 characters length");
            // return;
    }

    static void validate_salary(double salary) {
        if(salary < 5000)
            throw invalid_argument("you're poor salary must be at least $5000");
            // return;
    }

    static void validate_balance(double balance) {
        if(balance<1500)
            throw invalid_argument("you're poor balance must be at least $1500");
            // return;
    }
};

#endif