#pragma once
#include <fstream>
#include "Admin.h"
#include "MyParser.h"
using namespace std;

class FilesHelper
{
private:
    // save last method
    static void saveLastId(string fileName, int id)
    {
        ofstream file(fileName, ios::trunc);
        // trunc => تمسح أي محتوى قديم وتكتب الجديد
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
public:

    // getlast method
    static int getLastId(string fileName)
    {
        ifstream file(fileName, ios::in);
        int lastId;

        if (file.is_open())
        {
            file >> lastId; // take only one value "last id"

            file.close();
            return lastId;
        }
        else
        {
            return 0;
        }
    }
    //save client method
    static void saveClient(const Client& client)
    {
        int id = getLastId("ClientLastID.txt");
        string fileName = "ClientsData.txt";
        ofstream file(fileName, ios::app);
        if (file.is_open()) {

            
            file << id + 1<<"|"<<client.get_name()<<"|"<<client.get_password()<<"|"<<client.get_balance() << endl;
            file.close();
			saveLastId("ClientLastID.txt", id + 1);
        }

    }
    //save employee method
    static void saveEmployee(string fileName, string lastIdFile, const Employee& employee)
    {
        int id = getLastId(lastIdFile);
        ofstream file(fileName, ios::app);
        if (file.is_open()) {


            file << id + 1 << "|" << employee.get_name() << "|" << employee.get_password() << "|" << employee.get_Salary() << endl;
            file.close();
            saveLastId(lastIdFile, id + 1);
        }
    }

    // get Clients method
    static void getClients()
    {
        ifstream file("Clients.txt");
        string line;

        if (!file.is_open())
        {
            return;
        }
        while (getline(file, line))
        {
            if (line.empty()) continue;
			Client::setAllClients(MyParser::parseToClient(line));
        }

        file.close();
    }

    //get employees method
    static void getEmployees()
    {
        ifstream file("Employee.txt");
        string line;

        // if the file isn't open
        if (!file.is_open()) {

            // throw error
            return;
        }
        while (getline(file, line)) {
            if (line.empty()) continue;

			Employee::setAllEmployees(MyParser::parseToEmployee(line));
        }
    }

    //get admin method
    static void getAdmins()
    {
        ifstream file("Admins.txt");
        string line;

        // if the file isn't open
        if (!file.is_open()) {

            // throw error
            return; // get tf out
        }
        while (getline(file, line)) {
            if (line.empty()) continue;

			Admin::setAllAdmins(MyParser::parseToAdmin(line));
        }
    }

    //clear file method
    static void clearFile(const string& fileName, const string& lastIdFile)
    {
        // open fileName using truncate (trunc) to delete all the previous contents if the file exist
        // if the file doesn't exist it will create a new empty file
        ofstream outFile1(fileName, ios::trunc);
        if (!outFile1) {

            cerr << "Error: can not open file!" << fileName << endl;
        }
        outFile1.close();

        // open lastIdFile using truncate (trunc) to delete all the previous contents if the file exist
        // if the file doesn't exist it will create a new empty file
        ofstream outFile2(lastIdFile, ios::trunc);
        if (!outFile2) {

            cerr << "Error: can not open file!" << lastIdFile << endl;
        }
        outFile2.close();

    }

};