#include "materials/StockItem.hpp"

#include "core/Exceptions.hpp"

void StockItem::add(double amount) {
    quantity += amount;
}

void StockItem::remove(double amount) {
    if (amount > quantity) throw MaterialShortageException("Не хватает " + material.name);
    quantity -= amount;
}

bool StockItem::is_low() const {
    return quantity < min_level;
}
