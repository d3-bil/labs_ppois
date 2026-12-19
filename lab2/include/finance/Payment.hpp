#pragma once

#include "finance/BankAccount.hpp"
#include "finance/Invoice.hpp"

struct Payment {
    Invoice* invoice = nullptr;
    BankAccount* payer_account = nullptr;
    BankAccount* receiver_account = nullptr;
    double amount = 0.0;

    void execute();
    void refund();
};
