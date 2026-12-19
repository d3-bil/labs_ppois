#pragma once

#include "core/Constants.hpp"
#include "staff/Employee.hpp"

struct Salary {
    Employee* employee = nullptr;
    double hours = 0.0;
    double bonus = 0.0;
    double tax_rate = constants::kDefaultPayrollTaxRate;

    double gross() const;
    double net() const;
    void apply_bonus(double amount);
};
