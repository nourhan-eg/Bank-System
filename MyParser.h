#ifndef PARSER_H
#define PARSER_H

#pragma once

#include <vector>
#include <iostream> 
#include <sstream> 
#include <string>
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
    
};

#endif