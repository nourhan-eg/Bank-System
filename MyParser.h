#ifndef MYPARSER_H    // Changed from PARSER_H to match filename
#define MYPARSER_H

#include <string>
#include <vector>
#include <sstream>
#include <stdexcept>
using namespace std;

// Forward declarations
class Client;
class Employee;
class Admin;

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
    static Client parseToClient(const string& line);
    
	// parse to employee method 
    static Employee parseToEmployee(const string& line);

	//parse to admin method  
	static Admin parseToAdmin(const string &line);
    

};

#endif // MYPARSER_H