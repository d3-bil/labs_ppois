#pragma once

#include <string>

#include "core/ContactInfo.hpp"

struct Person {
    std::string first_name;
    std::string last_name;
    int birth_year = 0;
    ContactInfo contact;

    std::string full_name() const;
    int age(int current_year) const;
    bool is_adult(int current_year) const;
};
