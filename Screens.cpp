#include "Screens.h"
#include "ClientManager.h"
#include "EmployeeManager.h"
#include "AdminManager.h"
#include "FilesHelper.h"

void Screens::loginScreen(int c) {
    // Load all data files before login so every manager has consistent data
    FilesHelper::getClients();
    FilesHelper::getEmployees();
    FilesHelper::getAdmins();

    switch (c) {
    case 1: { // Client login
        cout << "\n--- Client Login ---\n";
        int id = Validation::readInt("Enter ID: ");
        string password = Validation::readToken("Enter Password: ");

        if (Client* client = ClientManager::login(id, password)) {
            ClientManager::clientOptions(client);
        }
        else {
            cout << "Invalid Client credentials\n";
            this_thread::sleep_for(chrono::milliseconds(1200));
        }
        break;
    }
    case 2: { // Employee login
        cout << "\n--- Employee Login ---\n";
        int id = Validation::readInt("Enter ID: ");
        string password = Validation::readToken("Enter Password: ");

        if (Employee* emp = EmployeeManager::login(id, password)) {
            EmployeeManager::employeeOptions(emp);
        }
        else {
            cout << "Invalid Employee credentials\n";
            this_thread::sleep_for(chrono::milliseconds(1200));
        }
        break;
    }
    case 3: { // Admin login
        cout << "\n--- Admin Login ---\n";
        int id = Validation::readInt("Enter ID: ");
        string password = Validation::readToken("Enter Password: ");

        if (Admin* admin = AdminManager::login(id, password)) {
            AdminManager::adminOptions(admin);
        }
        else {
            cout << "Invalid Admin credentials\n";
            this_thread::sleep_for(chrono::milliseconds(1200));
        }
        break;
    }
    default:
        invalid(c);
        break;
    }
}
