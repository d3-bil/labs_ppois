#pragma once

#include <string>

struct Material {
    std::string name;
    std::string unit;
    double price_per_unit = 0.0;
    double weight_per_unit = 0.0;

    double cost_for(double quantity) const;
    double total_weight(double quantity) const;
    void apply_discount(double percent);
};
