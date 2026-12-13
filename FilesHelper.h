#pragma once
#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include "Admin.h"
#include "MyParser.h"
using namespace std;

class FilesHelper
{
private:
    static void saveLastId(const string& fileName, int id)
    {
        ofstream file(fileName, ios::trunc);
        if (file.is_open())
        {
            file << id;
            file.close();
        }
        else
        {
            cout << "Error: Cannot open file " << fileName << endl;
        }
    }

    template <typename T, typename ParserFunc>
    static vector<T> loadRecords(const string& fileName, ParserFunc parser)
    {
        vector<T> records;
        ifstream file(fileName);
        if (!file.is_open()) return records;
        string line;
        while (getline(file, line))
        {
            if (line.empty()) continue;
            try
            {
                records.push_back(parser(line));
            }
            catch (const exception&)
            {
                continue;
            }
        }
        file.close();
        return records;
    }

    template <typename T, typename ParserFunc>
    static int resolveUniqueId(int requestedId, const string& dataFile, const string& lastIdFile, ParserFunc parser)
    {
        vector<T> existing = loadRecords<T>(dataFile, parser);
        int maxId = getLastId(lastIdFile);
        bool taken = false;
        for (const auto& item : existing)
        {
            if (item.get_id() > maxId) maxId = item.get_id();
            if (item.get_id() == requestedId) taken = true;
        }
        if (requestedId > 0 && !taken)
        {
            return requestedId;
        }
        return maxId + 1;
    }

public:
    static int getLastId(const string& fileName)
    {
        ifstream file(fileName, ios::in);
        int lastId = 0;

        if (file.is_open())
        {
            if (!(file >> lastId))
            {
                lastId = 0;
            }
            file.close();
            return lastId;
        }
        return 0;
    }

    // Save a new client and return assigned ID
    static int saveClient(const Client& client)
    {
        int id = resolveUniqueId<Client>(client.get_id(), "Clients.txt", "ClientsLastId.txt", MyParser::parseToClient);
        Client toSave(id, client.get_name(), client.get_password(), client.get_balance());

        ofstream file("Clients.txt", ios::app);
        if (file.is_open())
        {
            file << toSave.toString() << endl;
            file.close();
            int lastId = getLastId("ClientsLastId.txt");
            saveLastId("ClientsLastId.txt", max(lastId, id));
            Client::setAllClients(toSave);
        }
        else
        {
            cout << "Error: Cannot open Clients.txt\n";
        }
        return id;
    }

    // Save a new employee and return assigned ID
    static int saveEmployee(const Employee& employee)
    {
        int id = resolveUniqueId<Employee>(employee.get_id(), "Employee.txt", "LastEmployeeId.txt", MyParser::parseToEmployee);
        Employee toSave(id, employee.get_name(), employee.get_password(), employee.get_Salary());

        ofstream file("Employee.txt", ios::app);
        if (file.is_open())
        {
            file << toSave.toString() << endl;
            file.close();
            int lastId = getLastId("LastEmployeeId.txt");
            saveLastId("LastEmployeeId.txt", max(lastId, id));
            Employee::setAllEmployees(toSave);
        }
        else
        {
            cout << "Error: Cannot open Employee.txt\n";
        }
        return id;
    }

    // Save a new admin and return assigned ID
    static int saveAdmin(const Admin& admin)
    {
        int id = resolveUniqueId<Admin>(admin.get_id(), "Admin.txt", "LastAdminId.txt", MyParser::parseToAdmin);
        Admin toSave(id, admin.get_name(), admin.get_password(), admin.get_Salary());

        ofstream file("Admin.txt", ios::app);
        if (file.is_open())
        {
            file << toSave.toString() << endl;
            file.close();
            int lastId = getLastId("LastAdminId.txt");
            saveLastId("LastAdminId.txt", max(lastId, id));
            Admin::setAllAdmins(toSave);
        }
        else
        {
            cout << "Error: Cannot open Admin.txt\n";
        }
        return id;
    }

    // Load all clients
    static void getClients()
    {
        Client::getAllClients().clear();
        ifstream file("Clients.txt");
        string line;
        if (!file.is_open()) return;
        while (getline(file, line))
        {
            if (line.empty()) continue;
            try
            {
                Client::setAllClients(MyParser::parseToClient(line));
            }
            catch (const exception& e)
            {
                cerr << "Warning: skipping malformed client line: " << e.what() << endl;
            }
        }
        file.close();
    }

    // Load all employees
    static void getEmployees()
    {
        Employee::getAllEmployees().clear();
        ifstream file("Employee.txt");
        string line;
        if (!file.is_open()) return;
        while (getline(file, line))
        {
            if (line.empty()) continue;
            try
            {
                Employee::setAllEmployees(MyParser::parseToEmployee(line));
            }
            catch (const exception& e)
            {
                cerr << "Warning: skipping malformed employee line: " << e.what() << endl;
            }
        }
        file.close();
    }

    // Load all admins
    static void getAdmins()
    {
        Admin::getAllAdmins().clear();
        ifstream file("Admin.txt");
        string line;
        if (!file.is_open()) return;
        while (getline(file, line))
        {
            if (line.empty()) continue;
            try
            {
                Admin::setAllAdmins(MyParser::parseToAdmin(line));
            }
            catch (const exception& e)
            {
                cerr << "Warning: skipping malformed admin line: " << e.what() << endl;
            }
        }
        file.close();
    }

    // Persist full in-memory collections back to files
    static void saveAllClients()
    {
        ofstream file("Clients.txt", ios::trunc);
        if (!file.is_open())
        {
            cerr << "Error: Cannot write to Clients.txt\n";
            return;
        }
        for (const Client& c : Client::getAllClients())
        {
            file << c.toString() << '\n';
        }
        file.close();
    }

    static void saveAllEmployees()
    {
        ofstream file("Employee.txt", ios::trunc);
        if (!file.is_open())
        {
            cerr << "Error: Cannot write to Employee.txt\n";
            return;
        }
        for (const Employee& e : Employee::getAllEmployees())
        {
            file << e.toString() << '\n';
        }
        file.close();
    }

    static void saveAllAdmins()
    {
        ofstream file("Admin.txt", ios::trunc);
        if (!file.is_open())
        {
            cerr << "Error: Cannot write to Admin.txt\n";
            return;
        }
        for (const Admin& a : Admin::getAllAdmins())
        {
            file << a.toString() << '\n';
        }
        file.close();
    }

    // Clear file method
    static void clearFile(const string& fileName, const string& lastIdFile)
    {
        ofstream outFile1(fileName, ios::trunc);
        if (!outFile1)
        {
            cerr << "Error: can not open file! " << fileName << endl;
        }
        outFile1.close();

        ofstream outFile2(lastIdFile, ios::trunc);
        if (!outFile2)
        {
            cerr << "Error: can not open file! " << lastIdFile << endl;
        }
        else
        {
            outFile2 << 0;
        }
        outFile2.close();
    }
};
