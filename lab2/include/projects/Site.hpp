#pragma once

#include <vector>

#include "core/Address.hpp"
#include "equipment/Equipment.hpp"
#include "staff/Foreman.hpp"

struct Site {
    Address address;
    double area = 0.0;
    Foreman* foreman = nullptr;
    std::vector<Equipment*> equipment;

    void add_equipment(Equipment& item);
    void remove_equipment(Equipment& item);
    bool is_staffed() const;
};
