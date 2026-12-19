#pragma once

#include <string>

struct BankAccount {
    std::string number;
    std::string owner;
    double balance = 0.0;

    void deposit(double amount);
    void withdraw(double amount);
    void transfer(BankAccount& target, double amount);
};
