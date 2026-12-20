#pragma once

#include "materials/Material.hpp"
#include "materials/Supplier.hpp"

struct PurchaseOrder {
    int order_id = 0;
    Supplier* supplier = nullptr;
    Material material;
    double quantity = 0.0;
    bool delivered = false;

    void validate() const;
    double total_price() const;
    void mark_delivered();
    bool is_valid() const;
};
