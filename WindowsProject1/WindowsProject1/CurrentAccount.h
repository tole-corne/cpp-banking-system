#pragma once
#include "Account.h"

class CurrentAccount : public Account {
public:
    CurrentAccount(const std::wstring& accNum, const std::wstring& pin)
        : Account(accNum, pin, CURRENT) {
    }
};
