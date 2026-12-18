#pragma once

#include "materials/PurchaseOrder.hpp"
#include "materials/Warehouse.hpp"

struct MaterialDelivery {
    PurchaseOrder* order = nullptr;
    Warehouse* warehouse = nullptr;
    double delivered_qty = 0.0;
    int day = 0;

    bool is_complete() const;
    void unload();
};
