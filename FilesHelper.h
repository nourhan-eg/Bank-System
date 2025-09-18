#ifndef FILESHELPER_H
#define FILESHELPER_H

#pragma once

#include <iostream>
#include <fstream>
#include <string>
#include "Admin.h"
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
    //get admin method
    static void getAdmins(){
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
};

#endif