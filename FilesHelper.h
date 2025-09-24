#ifndef FILESHELPER_H
#define FILESHELPER_H

#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include "Admin.h"
#include "Client.h"
#include "Employee.h"
#include "MyParser.h"
using namespace std;

class FilesHelper
{
public:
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

    // getlast method
    static int getLast(string fileName)
    {
        ifstream file(fileName, ios::in);
        int lastId = 0;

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
    static void saveClient(const Client & c)
    {
        string fileName = "clients.txt";  
        ofstream file(fileName, ios::app);  
        if (file.is_open()) {
           
            string clientData = c.toString();  
            file << clientData << endl;  
            file.close();  
        }
        
    }
    //save employee method
    static void saveEmployee(string fileName, string lastIdFile, const Employee& e)
    {
           ofstream file(fileName, ios::app);
           if(file.is_open())
          {
              string empData = e.toString();
              file << empData << endl;
              file.close();
          }

         saveLastId(lastIdFile, e.get_id());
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

            Client client = MyParser::parseToClient(line);

            client.Display_info();
        }

        file.close();
    }
    
    //get employees method
    static void getEmployees()
    {
        ifstream file("Employee.txt");
        string line;

        // if the file isn't open
        if(!file.is_open()){

            // throw error
            return; 
        }


        while(getline(file, line)){
            if(line.empty()) continue;

            Employee employees = MyParser::parseToEmployee(line);
            
            employees.Display_info();
        }
    }

    //get admin method
    static void getAdmins()
    {
        ifstream file("Admins.txt");
        string line;

        // if the file isn't open
        if(!file.is_open()){

            // throw error
            return; // get tf out
        }

        while(getline(file, line)){
            if(line.empty()) continue;

            Admin admin = MyParser::parseToAdmin(line);
            
            admin.Display_info();
        }
    }

    //clear file method
    static void clearFile(const string& fileName, const string& lastIdFile)
    {
        // open fileName using truncate (trunc) to delete all the previous contents if the file exist
        // if the file doesn't exist it will create a new empty file
        ofstream outFile1(fileName, ios::trunc);
        if(!outFile1){

            cerr << "Error: can not open file!" << fileName << endl;
        }
        outFile1.close();

        // open lastIdFile using truncate (trunc) to delete all the previous contents if the file exist
        // if the file doesn't exist it will create a new empty file
        ofstream outFile2(lastIdFile, ios::trunc);
        if(!outFile2){

            cerr << "Error: can npt open file!" << lastIdFile << endl;
        }
        outFile2.close();
        
    }

};

#endif