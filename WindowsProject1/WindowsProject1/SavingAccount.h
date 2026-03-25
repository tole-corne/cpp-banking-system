#pragma once
#include "Account.h"

class SavingAccount : public Account {
public:
    SavingAccount(const std::wstring& accNum, const std::wstring& pin)
        : Account(accNum, pin, SAVINGS) {
    }
};
