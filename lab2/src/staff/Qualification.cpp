#include "staff/Qualification.hpp"

#include <algorithm>

bool Qualification::is_valid(int year) const {
    return year >= issued_year && year <= issued_year + valid_years;
}

int Qualification::expires_in(int year) const {
    return std::max(0, issued_year + valid_years - year);
}

void Qualification::upgrade() {
    ++level;
}
