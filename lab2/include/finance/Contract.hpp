#pragma once

#include <optional>
#include <string>

#include "customer/Client.hpp"
#include "projects/Project.hpp"

struct Contract {
    std::string number;
    Client* client = nullptr;
    Project* project = nullptr;
    double amount = 0.0;
    std::optional<int> signed_day;

    void sign(int day);
    bool is_signed() const;
    double penalty(int days_late) const;
};
