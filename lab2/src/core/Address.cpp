#include "core/Address.hpp"

#include "core/StringUtils.hpp"

std::string Address::full() const {
    return street + ", " + postal_code + " " + city + ", " + country;
}

bool Address::is_in_city(const std::string& city_name) const {
    return to_lower(city) == to_lower(city_name);
}

bool Address::same_as(const Address& other) const {
    return full() == other.full();
}
