#ifndef FILESHELPER_H
#define FILESHELPER_H

#pragma once

class FilesHelper
{
public:
       //save last method
	static void saveLast(string fileName, int id)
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
};

#endif