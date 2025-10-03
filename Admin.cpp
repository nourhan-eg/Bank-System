#include "Admin.h"
#include "MyParser.h"  
vector<Admin> Admin::allAdmins;

void Admin::addEmployee(const Employee& employee) {
    ofstream outFile("Employee.txt", ios::app);
    if (!outFile.is_open()) {
        cout << "Error: Cannot open Employee.txt ￣へ￣" << endl;
        return;
    }
    outFile << employee.toString() << endl;
    outFile.close();
    cout << "Employee added successfully ( ﾉ ﾟｰﾟ)ﾉ" << endl;
}

Employee* Admin::searchEmployee(int id) {
    ifstream file("Employee.txt");
    string line;
    if (!file.is_open()) {
        cout << "Error: Cannot open Employee.txt （︶^︶）\n";
        return nullptr;
    }
    while (getline(file, line)) {
        if (line.empty()) continue;
        Employee e = MyParser::parseToEmployee(line);
        if (e.get_id() == id) {
            file.close();
            return new Employee(e);
        }
    }
    file.close();
    cout << "Employee with ID " << id << " not found (>_<)\n";
    return nullptr;
}

void Admin::editEmployee(int id, const string& name, const string& password, double salary) {
    ifstream inFile("Employee.txt");
    if (!inFile.is_open()) {
        cout << "Error: Cannot open Employee.txt (>_<)" << endl;
        return;
    }
    vector<string> lines;
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        Employee employee = MyParser::parseToEmployee(line);
        if (employee.get_id() == id) {
            employee.set_name(name);
            employee.set_password(password);
            employee.set_Salary(salary);
            line = employee.toString();
            found = true;
        }
        lines.push_back(line);
    }
    inFile.close();

    if (!found) {
        cout << "Employee with ID " << id << " not found (>_<)" << endl;
        return;
    }

    ofstream outFile("Employee.txt", ios::trunc);
    if (!outFile.is_open()) {
        cout << "Error: Cannot write to Employee.txt (>_<)" << endl;
        return;
    }
    for (const string& l : lines) {
        outFile << l << '\n';
    }
    cout << "Employee with ID " << id << " updated successfully  ( ﾉ ﾟｰﾟ)ﾉ\n";
}

void Admin::listEmployee() {
    ifstream inFile("Employee.txt");
    if (!inFile.is_open()) {
        cout << "Error: can not open Employee.txt （︶^︶）" << endl;
        return;
    }
    cout << "--- Employees List ---" << endl;
    string line;
    while (getline(inFile, line)) {
        if (line.empty()) continue;
        Employee employee = MyParser::parseToEmployee(line);
        cout << employee.Display_info() << endl;
    }
    inFile.close();
    cout << "-------------------------" << endl;
}
