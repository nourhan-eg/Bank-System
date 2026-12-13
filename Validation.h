#ifndef VALIDATION_H
#define VALIDATION_H

#pragma once
#include <cctype>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
using namespace std;

class Validation
{
public:
    // Function to check if all chars in string are alphabetic
    static bool is_alpha(const string& str) {
        if (str.empty()) return false;
        for (char c : str) {
            if (!isalpha(static_cast<unsigned char>(c))) return false;
        }
        return true;
    }

    static void validate_name(const string& name) {
        if (!is_alpha(name) || name.size() < 5 || name.size() > 20)
            throw invalid_argument("Name must be 5-20 alphabetic characters");
    }

    static void validate_password(const string& password) {
        if (password.size() < 8 || password.size() > 20)
            throw invalid_argument("Password must be 8-20 characters length");
    }

    static void validate_salary(double salary) {
        if (salary < 5000)
            throw invalid_argument("Salary must be at least $5000");
    }

    static void validate_balance(double balance) {
        if (balance < 1500)
            throw invalid_argument("Balance must be at least $1500");
    }

    // Function to validate the login choice
    static bool validate_choice(int choice, int min, int max) {
        return (choice >= min && choice <= max);
    }

    // Safe input readers that handle non-numeric input and EOF gracefully
    static int readInt(const string& prompt) {
        int value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            if (cin.eof()) {
                throw runtime_error("End of input stream reached.");
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a valid integer.\n";
        }
    }

    static double readDouble(const string& prompt) {
        double value;
        while (true) {
            cout << prompt;
            if (cin >> value) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return value;
            }
            if (cin.eof()) {
                throw runtime_error("End of input stream reached.");
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input! Please enter a valid number.\n";
        }
    }

    static string readToken(const string& prompt) {
        string value;
        while (true) {
            cout << prompt;
            if (getline(cin >> ws, value)) {
                while (!value.empty() && (value.back() == '\r' || value.back() == ' ' || value.back() == '\t')) {
                    value.pop_back();
                }
                if (!value.empty()) return value;
            }
            if (cin.eof()) {
                throw runtime_error("End of input stream reached.");
            }
            cin.clear();
            cout << "Invalid input! Please try again.\n";
        }
    }

    static string readName(const string& prompt) {
        while (true) {
            string name = readToken(prompt);
            try {
                validate_name(name);
                return name;
            }
            catch (const invalid_argument& e) {
                cout << "Validation error: " << e.what() << "\n";
            }
        }
    }

    static string readPassword(const string& prompt) {
        while (true) {
            string password = readToken(prompt);
            try {
                validate_password(password);
                return password;
            }
            catch (const invalid_argument& e) {
                cout << "Validation error: " << e.what() << "\n";
            }
        }
    }

    static double readBalance(const string& prompt) {
        while (true) {
            double balance = readDouble(prompt);
            try {
                validate_balance(balance);
                return balance;
            }
            catch (const invalid_argument& e) {
                cout << "Validation error: " << e.what() << "\n";
            }
        }
    }

    static double readSalary(const string& prompt) {
        while (true) {
            double salary = readDouble(prompt);
            try {
                validate_salary(salary);
                return salary;
            }
            catch (const invalid_argument& e) {
                cout << "Validation error: " << e.what() << "\n";
            }
        }
    }
};
#endif
