#pragma once

#include "core/Constants.hpp"
#include "materials/Material.hpp"

struct StockItem {
    Material material;
    double quantity = 0.0;
    double min_level = constants::kDefaultMinStockLevel;

    void add(double amount);
    void remove(double amount);
    bool is_low() const;
};
