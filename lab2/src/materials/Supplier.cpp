#include "materials/Supplier.hpp"

#include "core/Exceptions.hpp"

bool Supplier::offers(const Material& material) const {
    for (const Material& entry : catalog) {
        if (entry.name == material.name) return true;
    }
    return false;
}

void Supplier::add_to_catalog(const Material& material) {
    catalog.push_back(material);
}

void Supplier::rate(double score) {
    if (score < 0 || score > constants::kMaxRating) throw InvalidMaterialDataException("Оценка вне диапазона");
    rating = (rating + score) * constants::kHalf;
}
