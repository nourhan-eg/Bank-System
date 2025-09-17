#ifndef PARSER_H
#define PARSER_H

#pragma once

#include <vector>
#include <iostream> 
#include <sstream> 
#include <string>
#include "Admin.h"
using namespace std;

class MyParser
{
public:
	//split method
	static vector<string> split(string line)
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

	static Admin parseToAdmin(string line){
		vector<string> tokens = split(line);
		int id = tokens[0];
		string name = tokens[1];
		string password = tokens[2];
		double salary = tokens[3];

		return Admin(id, name, password, salary);
	}
    
};

#endif