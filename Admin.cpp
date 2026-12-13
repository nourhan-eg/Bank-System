#include "Admin.h"
#include "MyParser.h"
#include <stdexcept>

vector<Admin> Admin::allAdmins;

void Admin::addEmployee(const Employee& employee) {
    ofstream outFile("Employee.txt", ios::app);
    if (!outFile.is_open()) {
        cout << "Error: Cannot open Employee.txt\n";
        return;
    }
    outFile << employee.toString() << endl;
    outFile.close();
    Employee::setAllEmployees(employee);
    cout << "Employee added successfully!" << endl;
}

Employee* Admin::searchEmployee(int targetId) {
    ifstream file("Employee.txt");
    string line;
    if (!file.is_open()) {
        cout << "Error: Cannot open Employee.txt\n";
        return nullptr;
    }
    while (getline(file, line)) {
        if (line.empty()) continue;
        try {
            Employee e = MyParser::parseToEmployee(line);
            if (e.get_id() == targetId) {
                file.close();
                return new Employee(e);
            }
        }
        catch (const exception&) {
            continue;
        }
    }
    file.close();
    return nullptr;
}

void Admin::editEmployee(int targetId, const string& empName, const string& empPassword, double empSalary) {
    ifstream inFile("Employee.txt");
    if (!inFile.is_open()) {
        cout << "Error: Cannot open Employee.txt!" << endl;
        return;
    }
    vector<Employee> employees;
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        try {
            Employee employee = MyParser::parseToEmployee(line);
            if (employee.get_id() == targetId) {
                employee.set_name(empName);
                employee.set_password(empPassword);
                employee.set_Salary(empSalary);
                found = true;
            }
            employees.push_back(employee);
        }
        catch (const exception&) {
            continue;
        }
    }
    inFile.close();

    if (!found) {
        cout << "Employee with ID " << targetId << " not found!" << endl;
        return;
    }

    ofstream outFile("Employee.txt", ios::trunc);
    if (!outFile.is_open()) {
        cout << "Error: Cannot write to Employee.txt!" << endl;
        return;
    }
    for (const Employee& emp : employees) {
        outFile << emp.toString() << '\n';
    }
    outFile.close();

    // Keep in-memory vector synchronized
    Employee::getAllEmployees() = employees;

    cout << "Employee with ID " << targetId << " updated successfully!\n";
}

void Admin::listEmployee() {
    ifstream inFile("Employee.txt");
    if (!inFile.is_open()) {
        cout << "Error: Cannot open Employee.txt" << endl;
        return;
    }
    cout << "--- Employees List ---" << endl;
    string line;
    bool empty = true;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        try {
            Employee employee = MyParser::parseToEmployee(line);
            cout << employee.Display_info() << endl;
            empty = false;
        }
        catch (const exception& e) {
            cout << "Skipping invalid employee record: " << e.what() << endl;
        }
    }
    if (empty) {
        cout << "No employees found in the system!" << endl;
    }
    inFile.close();
    cout << "-------------------------" << endl;
}
