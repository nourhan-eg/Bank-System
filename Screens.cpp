#include "Screens.h"
#include "ClientManager.h"
#include "EmployeeManager.h"
#include "AdminManager.h"
#include "FilesHelper.h"

void Screens::loginScreen(int c) {
    int id;
    string password;

    switch (c) {
    case 1: { // Client login
        Client::getAllClients().clear();      // Clear previous data
        FilesHelper::getClients(); // Load clients data from file before each login
        cout << "\n--- Client Login ---\n";
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Password: ";
        cin >> password;

        if (Client* client = ClientManager::login(id, password)) {
            ClientManager::clientOptions(client);
        }
        else {
            cout << "Invalid Client credentials \n";
        }
        break;
    }
    case 2: { // Employee login
        Employee::getAllEmployees().clear();      // Clear previous data
        FilesHelper::getEmployees(); // Load Employee data from file before each login
        cout << "\n--- Employee Login ---\n";
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Password: ";
        cin >> password;

        if (Employee* emp = EmployeeManager::login(id, password)) {
            EmployeeManager::employeeOptions(emp);
        }
        else {
            cout << "Invalid Employee credentials \n";
        }
        break;
    }
    case 3: { // Admin login
        Admin::getAllAdmins().clear();      // Clear previous data
        FilesHelper::getAdmins();          // Load Admin data from file before each login
        cout << "\n--- Admin Login ---\n";
        cout << "Enter ID: ";
        cin >> id;
        cout << "Enter Password: ";
        cin >> password;

        if (Admin* admin = AdminManager::login(id, password)) {
            AdminManager::adminOptions(admin);
        }
        else {
            cout << "Invalid Admin credentials \n";
        }
        break;
    }
    default:
        invalid(c);
        break;
    }
}