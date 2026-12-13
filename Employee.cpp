#include "Employee.h"
#include "MyParser.h"
#include <stdexcept>

vector<Employee> Employee::allEmployees;

vector<Employee>& Employee::getAllEmployees() {
    return allEmployees;
}

void Employee::setAllEmployees(const Employee& employee) {
    allEmployees.push_back(employee);
}

Employee::Employee(int empId, const string& empName, const string& empPassword, double empSalary)
    : Person(empId, empName, empPassword) {
    set_Salary(empSalary);
}

void Employee::set_Salary(double empSalary) {
    Validation::validate_salary(empSalary);
    this->salary = empSalary;
}

double Employee::get_Salary() const {
    return salary;
}

void Employee::addClient(Client client) {
    Client::setAllClients(client);
}

string Employee::Display_info() const {
    return Person::Display_info() + "Salary: " + to_string(salary) + "\n";
}

Client* Employee::searchClient(int targetId) {
    ifstream file("Clients.txt");
    string line;

    if (!file.is_open()) {
        cerr << "Error: could not open Clients.txt\n";
        return nullptr;
    }

    while (getline(file, line)) {
        if (line.empty()) continue;
        try {
            Client client = MyParser::parseToClient(line);
            if (client.get_id() == targetId) {
                file.close();
                return new Client(client);
            }
        }
        catch (const exception&) {
            continue;
        }
    }

    file.close();
    return nullptr;
}

void Employee::editClient(int targetId, string clientName, string clientPassword, double balance) {
    ifstream infile("Clients.txt");
    vector<Client> clients;
    string line;

    if (!infile.is_open()) {
        cerr << "Error: could not open Clients.txt\n";
        return;
    }

    while (getline(infile, line)) {
        if (line.empty()) continue;
        try {
            clients.push_back(MyParser::parseToClient(line));
        }
        catch (const exception&) {
            continue;
        }
    }
    infile.close();

    bool found = false;
    for (auto& client : clients) {
        if (client.get_id() == targetId) {
            client.set_name(clientName);
            client.set_password(clientPassword);
            client.set_balance(balance);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Client with ID " << targetId << " not found!\n";
        return;
    }

    ofstream outfile("Clients.txt", ios::trunc);
    if (!outfile.is_open()) {
        cerr << "Error: could not write to Clients.txt\n";
        return;
    }
    for (const auto& client : clients) {
        outfile << client.toString() << "\n";
    }
    outfile.close();

    // Keep in-memory vector synchronized
    Client::getAllClients() = clients;

    cout << "Client info updated successfully!\n";
}

string Employee::toString() const {
    return to_string(id) + "|" + name + "|" + password + "|" + to_string(salary);
}

void Employee::listClient() {
    ifstream file("Clients.txt");
    string line;

    if (!file.is_open()) {
        cout << "Error: could not open Clients.txt\n";
        return;
    }

    bool empty = true;
    while (getline(file, line)) {
        if (line.empty()) continue;
        try {
            Client client = MyParser::parseToClient(line);
            cout << client.Display_info() << "\n";
            empty = false;
        }
        catch (const exception& e) {
            cout << "Skipping invalid client record: " << e.what() << "\n";
        }
    }

    if (empty) {
        cout << "No clients found in the system!\n";
    }

    file.close();
}
