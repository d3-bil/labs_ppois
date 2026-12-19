#pragma once

#include <string>

struct Equipment {
    std::string name;
    std::string serial;
    double daily_cost = 0.0;
    bool available = true;
    double hours_used = 0.0;

    void reserve();
    void return_back();
    void wear(double hours);
};
