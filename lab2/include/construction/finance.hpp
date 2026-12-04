#pragma once
/// Деньги: счета, договоры, счета-фактуры, зарплаты, налоги.
#include <algorithm>
#include <map>
#include <optional>
#include <string>
#include <vector>
#include "constants.hpp"
#include "exceptions.hpp"
#include "people.hpp"
#include "projects.hpp"

namespace construction {

struct BankAccount {
    std::string number;
    std::string owner;
    double balance = 0.0;

    void deposit(double amount) { balance += amount; }
    void withdraw(double amount) {
        if (amount > balance) throw InsufficientFundsException("Недостаточно средств");
        balance -= amount;
    }
    void transfer(BankAccount& target, double amount) {
        withdraw(amount);
        target.deposit(amount);
    }
};

struct Contract {
    std::string number;
    Client* client = nullptr;
    Project* project = nullptr;
    double amount = 0.0;
    std::optional<int> signed_day;

    void sign(int day) {
        if (amount <= 0) throw InvalidProjectDataException("Сумма договора должна быть > 0");
        signed_day = day;
    }
    bool is_signed() const { return signed_day.has_value(); }
    double penalty(int days_late) const { return amount * constants::kDailyPenaltyRate * std::max(0, days_late); }
};

struct Invoice {
    std::string number;
    Contract* contract = nullptr;
    double amount = 0.0;
    int due_day = 0;
    bool paid = false;

    bool is_overdue(int day) const { return !paid && day > due_day; }
    void mark_paid() { paid = true; }
    double with_penalty(int day) const { return amount + contract->penalty(std::max(0, day - due_day)); }
};

struct Payment {
    Invoice* invoice = nullptr;
    BankAccount* payer_account = nullptr;
    BankAccount* receiver_account = nullptr;
    double amount = 0.0;

    void execute() {
        payer_account->transfer(*receiver_account, amount);
        if (amount >= invoice->amount) invoice->mark_paid();
    }
    void refund() {
        receiver_account->transfer(*payer_account, amount);
        invoice->paid = false;
    }
};

struct Budget {
    Project* project = nullptr;
    double planned = 0.0;
    double allocated = 0.0;

    void allocate(double amount) {
        if (allocated + amount > planned) throw BudgetExceededException("Нельзя выделить больше плана");
        allocated += amount;
    }
    double remaining() const { return planned - allocated; }
    bool is_exceeded() const { return project->spent > planned; }
};

struct Salary {
    Employee* employee = nullptr;
    double hours = 0.0;
    double bonus = 0.0;
    double tax_rate = constants::kDefaultPayrollTaxRate;

    double gross() const { return employee->base_salary + bonus; }
    double net() const { return gross() * (1 - tax_rate); }
    void apply_bonus(double amount) { bonus += amount; }
};

struct TaxCalculator {
    int year = constants::kDefaultTaxYear;
    double vat_rate = constants::kDefaultVatRate;
    double income_tax_rate = constants::kDefaultIncomeTaxRate;
    double social_rate = constants::kDefaultSocialRate;

    double vat(double amount) const { return amount * vat_rate; }
    double income_tax(double profit) const { return std::max(0.0, profit) * income_tax_rate; }
    double total_tax(double amount, double profit) const { return vat(amount) + income_tax(profit); }
};

struct ExpenseTracker {
    double limit = 0.0;
    std::vector<double> expenses;
    std::map<std::string, double> categories;

    void add_expense(const std::string& category, double amount) {
        expenses.push_back(amount);
        categories[category] += amount;
    }
    double total() const {
        double sum = 0;
        for (double expense : expenses) sum += expense;
        return sum;
    }
    double by_category(const std::string& category) const {
        auto found = categories.find(category);
        return found == categories.end() ? 0.0 : found->second;
    }
    bool is_over_limit() const { return total() > limit; }
};

struct Accountant : Employee {
    std::vector<BankAccount*> accounts;
    TaxCalculator* tax = nullptr;

    void pay_salary(const Salary& salary, BankAccount& account) { account.withdraw(salary.net()); }
    Invoice issue_invoice(Contract& contract, const std::string& number, int due_day) {
        Invoice invoice;
        invoice.number = number;
        invoice.contract = &contract;
        invoice.amount = contract.amount;
        invoice.due_day = due_day;
        return invoice;
    }
    double total_balance() const {
        double sum = 0;
        for (const BankAccount* account : accounts) sum += account->balance;
        return sum;
    }
};

}  // namespace construction
