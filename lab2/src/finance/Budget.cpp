#include "finance/Budget.hpp"

#include "core/Exceptions.hpp"

void Budget::allocate(double amount) {
    if (allocated + amount > planned) throw BudgetExceededException("Нельзя выделить больше плана");
    allocated += amount;
}

double Budget::remaining() const {
    return planned - allocated;
}

bool Budget::is_exceeded() const {
    return project->spent > planned;
}
