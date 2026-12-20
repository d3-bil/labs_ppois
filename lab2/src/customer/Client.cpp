#include "customer/Client.hpp"

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

void Client::deposit(double amount) {
    balance += amount;
}

void Client::pay(double amount) {
    if (amount > balance) throw InsufficientFundsException("У клиента не хватает денег");
    balance -= amount;
}

bool Client::is_vip() const {
    return projects_count >= constants::kVipProjectsCount;
}
