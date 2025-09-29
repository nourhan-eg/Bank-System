#include "MyParser.h"
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include <sstream>

// split method
vector<string> MyParser::split(const string& line)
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
Client MyParser::parseToClient(const string& line)
{
    vector<string> parts = split(line);

    int id = stoi(parts[0]);
    string name = parts[1];
    string password = parts[2];
    double balance = stod(parts[3]);
    return Client(id, name, password, balance);
}

// parse to employee method 
Employee MyParser::parseToEmployee(const string& line)
{
    vector<string> parts = split(line);

    int id = stoi(parts[0]);
    string name = parts[1];
    string password = parts[2];
    double salary = stod(parts[3]);

    return Employee(id, name, password, salary);
}

// parse to admin method  
Admin MyParser::parseToAdmin(const string& line)
{
    vector<string> parts = split(line);

    int id = stoi(parts[0]);
    string name = parts[1];
    string password = parts[2];
    double salary = stod(parts[3]);

    return Admin(id, name, password, salary);
}
