#include "finance/BankAccount.hpp"

#include "core/Exceptions.hpp"

void BankAccount::deposit(double amount) {
    balance += amount;
}

void BankAccount::withdraw(double amount) {
    if (amount > balance) throw InsufficientFundsException("Недостаточно средств");
    balance -= amount;
}

void BankAccount::transfer(BankAccount& target, double amount) {
    withdraw(amount);
    target.deposit(amount);
}
