#pragma once

#include <string>
#include <vector>

#include "core/Constants.hpp"
#include "core/ContactInfo.hpp"
#include "materials/Material.hpp"

struct Supplier {
    std::string name;
    ContactInfo contact;
    double rating = constants::kDefaultSupplierRating;
    std::vector<Material> catalog;

    bool offers(const Material& material) const;
    void add_to_catalog(const Material& material);
    void rate(double score);
};
