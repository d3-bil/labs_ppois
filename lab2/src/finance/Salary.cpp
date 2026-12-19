#include "finance/Salary.hpp"

double Salary::gross() const {
    return employee->base_salary + bonus;
}

double Salary::net() const {
    return gross() * (1 - tax_rate);
}

void Salary::apply_bonus(double amount) {
    bonus += amount;
}
