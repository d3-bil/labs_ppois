#pragma once

#include <vector>

#include "core/Address.hpp"
#include "materials/Material.hpp"
#include "materials/StockItem.hpp"

struct Warehouse {
    Address address;
    double capacity = 0.0;
    std::vector<StockItem> items;

    StockItem* find(const Material& material);
    double used_capacity() const;
    void receive(const Material& material, double quantity);
    void issue(const Material& material, double quantity);
};
