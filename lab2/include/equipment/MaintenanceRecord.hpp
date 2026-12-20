#pragma once

#include <string>

#include "equipment/Equipment.hpp"

struct MaintenanceRecord {
    Equipment* equipment = nullptr;
    std::string mechanic_name;
    int day = 0;
    double cost = 0.0;

    void perform();
    bool is_expensive(double limit) const;
};
