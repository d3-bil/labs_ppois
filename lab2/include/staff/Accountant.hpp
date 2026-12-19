#pragma once

#include <string>
#include <vector>

#include "finance/BankAccount.hpp"
#include "finance/Contract.hpp"
#include "finance/Invoice.hpp"
#include "finance/Salary.hpp"
#include "finance/TaxCalculator.hpp"
#include "staff/Employee.hpp"

struct Accountant : Employee {
    std::vector<BankAccount*> accounts;
    TaxCalculator* tax = nullptr;

    void pay_salary(const Salary& salary, BankAccount& account);
    Invoice issue_invoice(Contract& contract, const std::string& number, int due_day);
    double total_balance() const;
};
