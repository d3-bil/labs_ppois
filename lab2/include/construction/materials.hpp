#pragma once
/// Материалы, поставщики и склад.
#include <string>
#include <vector>
#include "constants.hpp"
#include "exceptions.hpp"
#include "people.hpp"

namespace construction {

struct Material {
    std::string name;
    std::string unit;
    double price_per_unit = 0.0;
    double weight_per_unit = 0.0;

    double cost_for(double quantity) const { return price_per_unit * quantity; }
    double total_weight(double quantity) const { return weight_per_unit * quantity; }
    void apply_discount(double percent) { price_per_unit *= 1 - percent / constants::kPercentBase; }
};

struct Supplier {
    std::string name;
    ContactInfo contact;
    double rating = constants::kDefaultSupplierRating;
    std::vector<Material> catalog;

    bool offers(const Material& material) const {
        for (const Material& entry : catalog) {
            if (entry.name == material.name) return true;
        }
        return false;
    }
    void add_to_catalog(const Material& material) { catalog.push_back(material); }
    void rate(double score) {
        if (score < 0 || score > constants::kMaxRating) throw InvalidMaterialDataException("Оценка вне диапазона");
        rating = (rating + score) * constants::kHalf;
    }
};

struct StockItem {
    Material material;
    double quantity = 0.0;
    double min_level = constants::kDefaultMinStockLevel;

    void add(double amount) { quantity += amount; }
    void remove(double amount) {
        if (amount > quantity) throw MaterialShortageException("Не хватает " + material.name);
        quantity -= amount;
    }
    bool is_low() const { return quantity < min_level; }
};

struct Warehouse {
    Address address;
    double capacity = 0.0;
    std::vector<StockItem> items;

    StockItem* find(const Material& material) {
        for (StockItem& item : items) {
            if (item.material.name == material.name) return &item;
        }
        return nullptr;
    }
    double used_capacity() const {
        double sum = 0;
        for (const StockItem& item : items) sum += item.material.total_weight(item.quantity);
        return sum;
    }
    void receive(const Material& material, double quantity) {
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
    void issue(const Material& material, double quantity) {
        StockItem* item = find(material);
        if (item == nullptr) throw MaterialShortageException(material.name + " нет на складе");
        item->remove(quantity);
    }
};

struct PurchaseOrder {
    int order_id = 0;
    Supplier* supplier = nullptr;
    Material material;
    double quantity = 0.0;
    bool delivered = false;

    void validate() const {
        if (quantity <= 0) throw InvalidMaterialDataException("Количество должно быть > 0");
    }
    double total_price() const { return material.cost_for(quantity); }
    void mark_delivered() { delivered = true; }
    bool is_valid() const { return supplier != nullptr && supplier->offers(material); }
};

struct MaterialDelivery {
    PurchaseOrder* order = nullptr;
    Warehouse* warehouse = nullptr;
    double delivered_qty = 0.0;
    int day = 0;

    bool is_complete() const { return delivered_qty >= order->quantity; }
    void unload() {
        warehouse->receive(order->material, delivered_qty);
        if (is_complete()) order->mark_delivered();
    }
};

}  // namespace construction
