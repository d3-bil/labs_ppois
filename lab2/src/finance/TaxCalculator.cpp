#include "finance/TaxCalculator.hpp"

#include <algorithm>

double TaxCalculator::vat(double amount) const {
    return amount * vat_rate;
}

double TaxCalculator::income_tax(double profit) const {
    return std::max(0.0, profit) * income_tax_rate;
}

double TaxCalculator::total_tax(double amount, double profit) const {
    return vat(amount) + income_tax(profit);
}
