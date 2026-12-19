#pragma once

#include <map>
#include <string>

#include "core/Constants.hpp"
#include "materials/Material.hpp"

struct Estimate {
    double labor_cost = 0.0;
    double contingency = constants::kDefaultContingency;
    std::string currency = constants::kDefaultCurrency;
    std::map<std::string, double> items;

    void add_item(const Material& material, double quantity);
    double total() const;
    double with_contingency() const;
};
