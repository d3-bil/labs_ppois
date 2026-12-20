#pragma once

#include <string>

struct Qualification {
    std::string name;
    int level = 1;
    int issued_year = 0;
    int valid_years = 0;

    bool is_valid(int year) const;
    int expires_in(int year) const;
    void upgrade();
};
