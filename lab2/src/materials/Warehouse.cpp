#include "materials/Warehouse.hpp"

#include "core/Exceptions.hpp"

StockItem* Warehouse::find(const Material& material) {
    for (StockItem& item : items) {
        if (item.material.name == material.name) return &item;
    }
    return nullptr;
}

double Warehouse::used_capacity() const {
    double sum = 0;
    for (const StockItem& item : items) sum += item.material.total_weight(item.quantity);
    return sum;
}

void Warehouse::receive(const Material& material, double quantity) {
    if (used_capacity() + material.total_weight(quantity) > capacity) {
        throw InvalidMaterialDataException("Склад переполнен");
    }
    StockItem* existing = find(material);
    if (existing != nullptr) {
        existing->add(quantity);
        return;
    }
    StockItem new_item;
    new_item.material = material;
    new_item.quantity = quantity;
    items.push_back(new_item);
}

void Warehouse::issue(const Material& material, double quantity) {
    StockItem* item = find(material);
    if (item == nullptr) throw MaterialShortageException(material.name + " нет на складе");
    item->remove(quantity);
}
