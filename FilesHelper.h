#ifndef FILESHELPER_H
#define FILESHELPER_H

#pragma once

class FilesHelper
{
public:
       //save last method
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
        file >> lastId;  //take only one value "last id"
   
        file.close();
        return lastId;
    }
    else
    {
        return 0;
    }
}
};

#endif