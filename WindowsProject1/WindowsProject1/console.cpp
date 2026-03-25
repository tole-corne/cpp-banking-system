#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
using namespace std;

enum AccountType { CURRENT, SAVINGS }; // Account types

struct Account {
    string accountNumber;
    string name;
    string password;
    double balance;
    AccountType type; // Store account type (current/savings)
    Account* next;
};

class BankManagementSystem {
private:
    Account* head;
    string dataFile; // Name of the file for data persistence

public:
    BankManagementSystem() : head(NULL), dataFile("data.txt") {}

    void addAccount() {
        Account* newAccount = new Account;
        cout << "Enter Account Number: ";
        cin >> newAccount->accountNumber;

        if (isAccountNumberUnique(newAccount->accountNumber)) {
            cout << "Enter Name: ";
            cin.ignore();
            getline(cin, newAccount->name);
            cout << "Set Password: ";
            cin >> newAccount->password;
            cout << "Enter Initial Balance: ";
            cin >> newAccount->balance;

            // Choose account type
            int accountChoice;
            cout << "Choose Account Type (1. Current, 2. Savings): ";
            cin >> accountChoice;
            newAccount->type = (accountChoice == 1) ? CURRENT : SAVINGS;

            newAccount->next = NULL;

            if (head == NULL) {
                head = newAccount;
            }
            else {
                Account* current = head;
                while (current->next != NULL) {
                    current = current->next;
                }
                current->next = newAccount;
            }

            cout << "\nAccount Added Successfully!" << endl;

            // Save the account to the file
            saveAccountsToFile();
        }
        else {
            cout << "\nAccount Number is not unique. Please enter a unique account number." << endl;
            delete newAccount;  // Free memory for the invalid account
        }
    }

    bool isAccountNumberUnique(const string& accountNumber) {
        Account* current = head;
        while (current != NULL) {
            if (current->accountNumber == accountNumber) {
                return false;  // Account number already exists
            }
            current = current->next;
        }
        return true;  // Account number is unique
    }

    // Login functionality
    Account* login() {
        string accountNumber, password;
        cout << "Enter Account Number: ";
        cin >> accountNumber;
        cout << "Enter Password: ";
        cin >> password;

        Account* account = findAccount(accountNumber, password);
        if (account != NULL) {
            cout << "Login successful!\n";
            return account;
        }
        else {
            cout << "Invalid account number or password.\n";
            return NULL;
        }
    }

    // Signup functionality (this is similar to `addAccount`)
    void signUp() {
        addAccount();  // Simply reusing the addAccount method for signup functionality
    }

    Account* findAccount(const string& accountNumber, const string& password) {
        Account* current = head;
        while (current != NULL) {
            if (current->accountNumber == accountNumber && current->password == password) {
                return current;  // Account found with matching account number and password
            }
            current = current->next;
        }
        return NULL;  // Account not found or password doesn't match
    }

    // Calculate interest for Savings Account (let's assume a simple annual interest of 5%)
    void calculateInterest(Account* account) {
        if (account->type == SAVINGS) {
            double interest = account->balance * 0.05;  // 5% annual interest
            account->balance += interest;
            cout << "Interest of 5% has been applied. New balance: " << account->balance << endl;
        }
        else {
            cout << "This is not a Savings account, no interest applied." << endl;
        }
    }

    void depositFunds(Account* account) {
        double amount;
        cout << "Enter Deposit Amount: ";
        cin >> amount;

        if (amount > 0) {
            account->balance += amount;
            cout << "Deposit successful! New balance: " << account->balance << endl;

            saveAccountsToFile();
        }
        else {
            cout << "Invalid deposit amount." << endl;
        }
    }

    void withdrawFunds(Account* account) {
        double amount;
        cout << "Enter Withdrawal Amount: ";
        cin >> amount;

        if (account->balance >= amount) {
            account->balance -= amount;
            cout << "Withdrawal successful! New balance: " << account->balance << endl;

            saveAccountsToFile();
        }
        else {
            cout << "Insufficient funds!" << endl;
        }
    }

    void transferFunds(Account* sender, Account* recipient) {
        double amount;
        cout << "Enter Transfer Amount: ";
        cin >> amount;

        if (sender->balance >= amount) {
            sender->balance -= amount;
            recipient->balance += amount;
            cout << "Transfer successful! New balances: Sender - " << sender->balance << ", Recipient - " << recipient->balance << endl;

            saveAccountsToFile();
        }
        else {
            cout << "Insufficient funds!" << endl;
        }
    }

    void displayAccountStatement(Account* account) {
        cout << "\n--- Account Statement ---" << endl;
        cout << "Account Number: " << account->accountNumber << endl;
        cout << "Name: " << account->name << endl;
        cout << "Balance: " << account->balance << endl;
        cout << "Account Type: " << (account->type == SAVINGS ? "Savings" : "Current") << endl;
        cout << "-------------------------" << endl;
    }

    // Saving accounts to file
    void saveAccountsToFile() {
        ofstream outputFile(dataFile.c_str());
        if (outputFile.is_open()) {
            Account* current = head;
            while (current != NULL) {
                outputFile << current->accountNumber << "," << current->name << "," << current->password << ","
                    << current->balance << "," << (current->type == SAVINGS ? "SAVINGS" : "CURRENT") << endl;
                current = current->next;
            }
            outputFile.close();
        }
        else {
            cout << "Error saving data to file!" << endl;
        }
    }

    // Load accounts from file
    void loadAccountsFromFile() {
        ifstream inputFile(dataFile.c_str());
        if (inputFile.is_open()) {
            string line;
            while (getline(inputFile, line)) {
                stringstream ss(line);
                string accountNumber, name, password, accountTypeStr;
                double balance;
                getline(ss, accountNumber, ',');
                getline(ss, name, ',');
                getline(ss, password, ',');
                ss >> balance;
                getline(ss, accountTypeStr);

                Account* newAccount = new Account;
                newAccount->accountNumber = accountNumber;
                newAccount->name = name;
                newAccount->password = password;
                newAccount->balance = balance;
                newAccount->type = (accountTypeStr == "SAVINGS" ? SAVINGS : CURRENT);
                newAccount->next = NULL;

                if (head == NULL) {
                    head = newAccount;
                }
                else {
                    Account* current = head;
                    while (current->next != NULL) {
                        current = current->next;
                    }
                    current->next = newAccount;
                }
            }
            inputFile.close();
        }
        else {
            cout << "Error loading data from file!" << endl;
        }
    }

    void menu() {
        // Load accounts from the file when the program starts
        loadAccountsFromFile();

        int choice;
        while (true) {
            cout << "\t\t=========================================" << endl;
            cout << "\t\t\t   Bank Management" << endl;
            cout << "\t\t=========================================" << endl;
            cout << "\t\tPlease select an option:" << endl;
            cout << "\t\t1. Sign Up" << endl;
            cout << "\t\t2. Login" << endl;
            cout << "\t\t3. Exit" << endl;
            cout << "\t\t=========================================" << endl;
            cout << "\t\tEnter your choice: ";
            cin >> choice;

            switch (choice) {
            case 1:
                signUp();
                break;
            case 2: {
                Account* loggedInAccount = login();
                if (loggedInAccount != NULL) {
                    int loggedInChoice;
                    while (true) {
                        cout << "\t\t1. Deposit Funds" << endl;
                        cout << "\t\t2. Withdraw Funds" << endl;
                        cout << "\t\t3. Transfer Funds" << endl;
                        cout << "\t\t4. View Account Statement" << endl;
                        cout << "\t\t5. Calculate Interest" << endl;
                        cout << "\t\t6. Logout" << endl;
                        cout << "\t\tEnter your choice: ";
                        cin >> loggedInChoice;

                        switch (loggedInChoice) {
                        case 1:
                            depositFunds(loggedInAccount);
                            break;
                        case 2:
                            withdrawFunds(loggedInAccount);
                            break;
                        case 3: {
                            string recipientAccountNumber;
                            cout << "Enter recipient account number: ";
                            cin >> recipientAccountNumber;
                            Account* recipient = findAccount(recipientAccountNumber, loggedInAccount->password);
                            if (recipient != NULL) {
                                transferFunds(loggedInAccount, recipient);
                            }
                            else {
                                cout << "Recipient not found!" << endl;
                            }
                            break;
                        }
                        case 4:
                            displayAccountStatement(loggedInAccount);
                            break;
                        case 5:
                            calculateInterest(loggedInAccount);
                            break;
                        case 6:
                            cout << "Logging out..." << endl;
                            break;
                        default:
                            cout << "Invalid choice!" << endl;
                        }

                        if (loggedInChoice == 6) break; // Logout
                    }
                }
                break;
            }
            case 3:
                return;
            default:
                cout << "Invalid choice!" << endl;
            }
        }
    }
};

int main() {
    BankManagementSystem bankManagementSystem;
    bankManagementSystem.menu();
    return 0;
}
