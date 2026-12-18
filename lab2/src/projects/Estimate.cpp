#include "projects/Estimate.hpp"

void Estimate::add_item(const Material& material, double quantity) {
    items[material.name] += material.cost_for(quantity);
}

double Estimate::total() const {
    double sum = labor_cost;
    for (const auto& entry : items) sum += entry.second;
    return sum;
}

double Estimate::with_contingency() const {
    return total() * (1 + contingency);
}
