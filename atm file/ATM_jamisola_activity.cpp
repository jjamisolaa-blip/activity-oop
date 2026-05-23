#include <iostream>
#include <vector>
#include <fstream>
#include <string>

using namespace std;

class Account {
private:
    int id;
    string name;
    string pin;
    double balance;

public:
    // Constructor
    Account(int id, string name, string pin, double balance) {
        this->id = id;
        this->name = name;
        this->pin = pin;
        this->balance = balance;
    }

    // Getters
    string getName() const {
        return name;
    }

    string getPin() const {
        return pin;
    }

    double getBalance() const {
        return balance;
    }

    // Deposit
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Successfully deposited $" << amount << endl;
        } else {
            cout << "Invalid deposit amount!" << endl;
        }
    }

    // Withdraw
    bool withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient funds!" << endl;
            return false;
        }

        if (amount <= 0) {
            cout << "Invalid amount!" << endl;
            return false;
        }

        balance -= amount;
        cout << "Successfully withdrew $" << amount << endl;
        return true;
    }

    // Change PIN
    void changePin(string newPin) {
        pin = newPin;
        cout << "PIN changed successfully!" << endl;
    }

    // Convert object to string
    string toString() const {
        return to_string(id) + " " +
               name + " " +
               pin + " " +
               to_string(balance);
    }
};

class ATM {
private:
    vector<Account> accounts;
    int currentUserIndex;

public:
    ATM() {
        currentUserIndex = -1;
        loadAccounts();
    }

    // Load accounts from file
    void loadAccounts() {
        ifstream file("accounts.txt");

        int id;
        string name, pin;
        double balance;

        while (file >> id >> name >> pin >> balance) {
            accounts.push_back(Account(id, name, pin, balance));
        }

        file.close();

        // Default account if file is empty
        if (accounts.empty()) {
            accounts.push_back(Account(1, "admin", "1234", 1000));
            saveAccounts();
        }
    }

    // Save accounts to file
    void saveAccounts() {
        ofstream file("accounts.txt");

        for (int i = 0; i < accounts.size(); i++) {
            file << accounts[i].toString() << endl;
        }

        file.close();
    }

    // Login
    bool login() {
        string inputName;
        string inputPin;

        cout << "===== ATM LOGIN =====" << endl;

        cout << "Enter Name: ";
        cin >> inputName;

        cout << "Enter PIN: ";
        cin >> inputPin;

        for (int i = 0; i < accounts.size(); i++) {
            if (accounts[i].getName() == inputName &&
                accounts[i].getPin() == inputPin) {

                currentUserIndex = i;

                cout << "Login Successful!" << endl;
                return true;
            }
        }

        cout << "Invalid Name or PIN!" << endl;
        return false;
    }

    // Menu
    void showMenu() {
        int choice;
        Account &user = accounts[currentUserIndex];

        do {
            cout << "\n===== ATM MENU =====" << endl;
            cout << "1. Check Balance" << endl;
            cout << "2. Deposit" << endl;
            cout << "3. Withdraw" << endl;
            cout << "4. Change PIN" << endl;
            cout << "5. Logout" << endl;
            cout << "Enter choice: ";
            cin >> choice;

            switch (choice) {

            case 1:
                cout << "Current Balance: $" << user.getBalance() << endl;
                break;

            case 2: {
                double amount;

                cout << "Enter amount: ";
                cin >> amount;

                user.deposit(amount);
                saveAccounts();
                break;
            }

            case 3: {
                double amount;

                cout << "Enter amount: ";
                cin >> amount;

                if (user.withdraw(amount)) {
                    saveAccounts();
                }

                break;
            }

            case 4: {
                string newPin;

                cout << "Enter new PIN: ";
                cin >> newPin;

                user.changePin(newPin);
                saveAccounts();
                break;
            }

            case 5:
                cout << "Logged out successfully!" << endl;
                break;

            default:
                cout << "Invalid choice!" << endl;
            }

        } while (choice != 5);
    }
};

int main() {
    ATM myATM;

    if (myATM.login()) {
        myATM.showMenu();
    }

    return 0;
}