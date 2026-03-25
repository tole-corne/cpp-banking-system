#pragma once
#include <string>
#include <fstream>

enum AccountType { SAVINGS, CURRENT };

class Account {
protected:
    std::wstring accountNumber;
    std::wstring pin;
    AccountType type;

public:
    Account(const std::wstring& accNum, const std::wstring& pin, AccountType accType)
        : accountNumber(accNum), pin(pin), type(accType) {
    }

    virtual void saveToFile() {
        std::wofstream file("accounts.txt", std::ios::app);
        file << accountNumber << L" " << pin << L" " << (type == SAVINGS ? L"Savings" : L"Current") << std::endl;
        file.close();
    }

    virtual ~Account() {}


};
