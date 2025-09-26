#ifndef PARSER_H
#define PARSER_H

#pragma once

#include <vector>
#include <iostream> 
#include <sstream> 
#include <string>
#include "Admin.h"
#include "Employee.h"
#include "Client.h"
using namespace std;

class MyParser
{
public:
	//split method
	static vector<string> split(const string& line)
	{
		vector<string> data;
		stringstream ss(line);
		string part;

		while (getline(ss, part, '|'))
		{
			data.push_back(part);
		}
		return data;
	}
    
	 // parse to client method 
    static Client parseToClient(const string& line) {
        vector<string> parts = split(line);

        int id = stoi(parts[0]);       
        string name = parts[1];
        string password = parts[2];
        double balance = stod(parts[3]); 
        return Client(id, name, password, balance);
    }
    
	// parse to employee method 
    static Employee parseToEmployee(const string& line) {
        vector<string> parts = split(line);

        int id = stoi(parts[0]);   
        string name = parts[1];
        string password = parts[2];
        double salary = stod(parts[3]); 

        return Employee(id, name, password, salary);
    }

	//parse to admin method  
	static Admin parseToAdmin(const string &line){

		vector<string> parts = split(line);

		// extract and store info
		int id = stoi(parts[0]); // string to int
		string name = parts[1]; 
		string password = parts[2];
		double salary = stod(parts[3]); // string to double

		// return new admin object
		return Admin(id, name, password, salary);
	}
    

};

#endif