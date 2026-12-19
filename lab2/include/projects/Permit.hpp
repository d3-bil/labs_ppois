#pragma once

#include <string>

struct Permit {
    std::string number;
    int issued_day = 0;
    int valid_days = 0;
    std::string authority;
    bool revoked = false;

    bool is_valid(int day) const;
    void revoke();
    void extend(int days);
};
