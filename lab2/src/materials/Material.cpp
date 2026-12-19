#include "materials/Material.hpp"

#include "core/Constants.hpp"

double Material::cost_for(double quantity) const {
    return price_per_unit * quantity;
}

double Material::total_weight(double quantity) const {
    return weight_per_unit * quantity;
}

void Material::apply_discount(double percent) {
    price_per_unit *= 1 - percent / constants::kPercentBase;
}
