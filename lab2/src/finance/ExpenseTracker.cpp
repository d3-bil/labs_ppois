#include "finance/ExpenseTracker.hpp"

void ExpenseTracker::add_expense(const std::string& category, double amount) {
    expenses.push_back(amount);
    categories[category] += amount;
}

double ExpenseTracker::total() const {
    double sum = 0;
    for (double expense : expenses) sum += expense;
    return sum;
}

double ExpenseTracker::by_category(const std::string& category) const {
    auto found = categories.find(category);
    return found == categories.end() ? 0.0 : found->second;
}

bool ExpenseTracker::is_over_limit() const {
    return total() > limit;
}
