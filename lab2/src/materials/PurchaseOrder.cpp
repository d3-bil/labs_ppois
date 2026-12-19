#include "materials/PurchaseOrder.hpp"

#include "core/Exceptions.hpp"

void PurchaseOrder::validate() const {
    if (quantity <= 0) throw InvalidMaterialDataException("Количество должно быть > 0");
}

double PurchaseOrder::total_price() const {
    return material.cost_for(quantity);
}

void PurchaseOrder::mark_delivered() {
    delivered = true;
}

bool PurchaseOrder::is_valid() const {
    return supplier != nullptr && supplier->offers(material);
}
