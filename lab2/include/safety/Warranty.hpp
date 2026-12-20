#pragma once

#include <string>
#include <vector>

#include "projects/Project.hpp"

struct Warranty {
    Project* project = nullptr;
    int years = 1;
    int start_day = 0;
    std::vector<std::string> covered_items;

    bool is_valid(int day) const;
    void extend(int extra_years);
    bool covers(const std::string& item) const;
};
