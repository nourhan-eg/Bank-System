#pragma once
#include <vector>
#include <string>
using namespace std;

class Client;
class Employee;
class Admin;

class MyParser
{
public:
    static vector<string> split(const string& line);

    static Client parseToClient(const string& line);
    static Employee parseToEmployee(const string& line);
    static Admin parseToAdmin(const string& line);
};
