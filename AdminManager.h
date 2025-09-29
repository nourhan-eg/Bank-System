#pragma once
#include "Admin.h"
#include <iostream>
class AdminManager
{
public:
	// login method
	static Admin* login(int id, string password)
	{
		for (Admin& admin : Admin::getAllAdmins())
		{
			if (admin.get_id() == id && admin.get_password() == password) {
				return &admin; // Return pointer to the found client
			}
		}
		return nullptr; // Return nullptr if no matching client is found
	}
};

