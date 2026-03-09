#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>

using namespace std;

// A simple hashing function for passwords
// Note: In a production environment, use a robust library like OpenSSL or bcrypt
string hashPassword(const string& password) {
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }
    stringstream ss;
    ss << hex << setw(16) << setfill('0') << hash;
    return ss.str();
}

class UserSystem {
private:
    const string dbFile = "users.dat";

    bool userExists(const string& username) {
        ifstream file(dbFile);
        string line, u, p;
        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, u, ':');
            if (u == username) return true;
        }
        return false;
    }

public:
    void registerUser() {
        string username, password;
        cout << "\n--- Registration ---" << endl;
        cout << "Enter username: ";
        cin >> username;

        if (userExists(username)) {
            cout << "Error: Username already exists!" << endl;
            return;
        }

        cout << "Enter password: ";
        cin >> password;

        if (password.length() < 6) {
            cout << "Error: Password must be at least 6 characters long!" << endl;
            return;
        }

        string hashed = hashPassword(password);

        ofstream file(dbFile, ios::app);
        if (file.is_open()) {
            file << username << ":" << hashed << endl;
            file.close();
            cout << "Registration successful for " << username << "!" << endl;
        } else {
            cout << "Error: Could not open database file!" << endl;
        }
    }

    void loginUser() {
        string username, password;
        cout << "\n--- Login ---" << endl;
        cout << "Enter username: ";
        cin >> username;
        cout << "Enter password: ";
        cin >> password;

        string hashedInput = hashPassword(password);

        ifstream file(dbFile);
        string line, u, p;
        bool found = false;

        while (getline(file, line)) {
            stringstream ss(line);
            getline(ss, u, ':');
            getline(ss, p, ':');

            if (u == username && p == hashedInput) {
                found = true;
                break;
            }
        }

        if (found) {
            cout << "Login successful! Welcome, " << username << "." << endl;
        } else {
            cout << "Error: Invalid username or password." << endl;
        }
    }
};

int main() {
    UserSystem system;
    int choice;

    while (true) {
        cout << "\n=== Login & Registration System ===" << endl;
        cout << "1. Register" << endl;
        cout << "2. Login" << endl;
        cout << "3. Exit" << endl;
        cout << "Select an option: ";
        
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(1000, '\n');
            continue;
        }

        switch (choice) {
            case 1:
                system.registerUser();
                break;
            case 2:
                system.loginUser();
                break;
            case 3:
                cout << "Exiting. Goodbye!" << endl;
                return 0;
            default:
                cout << "Invalid option. Please try again." << endl;
        }
    }

    return 0;
}
