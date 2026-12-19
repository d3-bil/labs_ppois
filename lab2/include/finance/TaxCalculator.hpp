#pragma once

#include "core/Constants.hpp"

struct TaxCalculator {
    int year = constants::kDefaultTaxYear;
    double vat_rate = constants::kDefaultVatRate;
    double income_tax_rate = constants::kDefaultIncomeTaxRate;
    double social_rate = constants::kDefaultSocialRate;

    double vat(double amount) const;
    double income_tax(double profit) const;
    double total_tax(double amount, double profit) const;
};
