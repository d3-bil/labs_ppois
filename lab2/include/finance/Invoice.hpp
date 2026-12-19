#pragma once

#include <string>

#include "finance/Contract.hpp"

struct Invoice {
    std::string number;
    Contract* contract = nullptr;
    double amount = 0.0;
    int due_day = 0;
    bool paid = false;

    bool is_overdue(int day) const;
    void mark_paid();
    double with_penalty(int day) const;
};
