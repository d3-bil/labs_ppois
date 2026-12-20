#pragma once

#include <string>

#include "core/Address.hpp"

struct ContactInfo {
    std::string phone;
    std::string email;
    Address address;

    bool is_valid_email() const;
    void update_phone(const std::string& new_phone);
    void move(const Address& new_address);
};
