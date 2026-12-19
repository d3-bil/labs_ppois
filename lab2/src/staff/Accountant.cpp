#include "staff/Accountant.hpp"

void Accountant::pay_salary(const Salary& salary, BankAccount& account) {
    account.withdraw(salary.net());
}

Invoice Accountant::issue_invoice(Contract& contract, const std::string& number, int due_day) {
    Invoice invoice;
    invoice.number = number;
    invoice.contract = &contract;
    invoice.amount = contract.amount;
    invoice.due_day = due_day;
    return invoice;
}

double Accountant::total_balance() const {
    double sum = 0;
    for (const BankAccount* account : accounts) sum += account->balance;
    return sum;
}
