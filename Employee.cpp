#include "Employee.h"
#include "MyParser.h"  

vector<Employee> Employee::allEmployees;

vector<Employee>& Employee::getAllEmployees() {
    return allEmployees;
}

void Employee::setAllEmployees(const Employee& employee) {
    allEmployees.push_back(employee);
}

Employee::Employee(int id, const string& name, const string& password, double salary)
    : Person(id, name, password) {
    set_Salary(salary);
}

void Employee::set_Salary(double salary) {
    Validation::validate_salary(salary);
    this->salary = salary;
}

double Employee::get_Salary() const {
    return salary;
}

void Employee::addClient(Client client) {
    Client::setAllClients(client);
}

string Employee::Display_info() const {
    return Person::Display_info() + "\nSalary : " + to_string(salary) + "\n";
}

Client* Employee::searchClient(int id) {
    ifstream file("Clients.txt");
    string line;

    if (!file.is_open()) {
        cerr << "Error: could not open Clients.txt\n";
        return nullptr;
    }

    while (getline(file, line)) {
        if (line.empty()) continue;
        Client client = MyParser::parseToClient(line);
        if (client.get_id() == id) {
            file.close();
            return new Client(client);
        }
    }

    file.close();
    return nullptr;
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
        Client client = MyParser::parseToClient(line);
        cout << client.Display_info() << "\n";
        empty = false;
    }

    if (empty) {
        cout << "No clients found in the system (x_x)\n";
    }

    file.close();
}

void Employee::editClient(int id, string name, string password, double balance) {
    ifstream infile("Clients.txt");
    vector<Client> clients;
    string line;

    if (!infile.is_open()) {
        cerr << "Error: could not open Clients.txt\n";
        return;
    }

    while (getline(infile, line)) {
        if (line.empty()) continue;
        clients.push_back(MyParser::parseToClient(line));
    }
    infile.close();

    bool found = false;
    for (auto& client : clients) {
        if (client.get_id() == id) {
            client.set_name(name);
            client.set_password(password);
            client.set_balance(balance);
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "Client with ID " << id << " not found (x_x)\n";
        return;
    }

    ofstream outfile("Clients.txt", ios::trunc);
    for (auto& client : clients) {
        outfile << client.toString() << "\n";
    }
    outfile.close();

    cout << "Client info updated successfully.\n";
}

string Employee::toString() const {
    return to_string(id) + "|" + name + "|" + password + "|" + to_string(salary);
}
