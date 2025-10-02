#pragma once
#include "Admin.h"
#include <iostream>

class AdminManager {
private:
    // Make constructor and destructor private since all methods are static
    AdminManager() {}
    ~AdminManager() {}

public:
    // Prevent copying
    AdminManager(const AdminManager&) = delete;
    AdminManager& operator=(const AdminManager&) = delete;

	// login method
	static Admin* login(int id, string password)
	{
		for (Admin &admin : Admin::getAllAdmins())
		{
			if (admin.get_id() == id && admin.get_password() == password)
			{
				return &admin; // Return pointer to the found client
			}
		}
		return nullptr; // Return nullptr if no matching client is found
	}

	// Displays the employee management menu options
	static void printEmployeeMenu()
	{

		
		// First, it checks if there are any admins in the system
		// If there are admins, it calls the listEmployee() method on the first admin
		if (!Admin::getAllAdmins().empty()) {
			Admin::getAllAdmins()[0].listEmployee();
		}
		
		cout << "\nEmployee Management Options:\n";
		cout << "1. Add New Employee\n";
		cout << "2. List All Employees\n";
		cout << "3. Search for Employee\n";
		cout << "4. Edit Employee Info\n";
		cout << "5. Return to Main Menu\n";
	}
};
