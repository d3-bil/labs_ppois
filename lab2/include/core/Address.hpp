#pragma once

#include <string>

#include "core/Constants.hpp"

struct Address {
    std::string street;
    std::string city;
    std::string postal_code;
    std::string country = constants::kDefaultCountry;

    std::string full() const;
    bool is_in_city(const std::string& city_name) const;
    bool same_as(const Address& other) const;
};
