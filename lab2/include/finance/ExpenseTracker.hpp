#pragma once

#include <map>
#include <string>
#include <vector>

struct ExpenseTracker {
    double limit = 0.0;
    std::vector<double> expenses;
    std::map<std::string, double> categories;

    void add_expense(const std::string& category, double amount);
    double total() const;
    double by_category(const std::string& category) const;
    bool is_over_limit() const;
};
