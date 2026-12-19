#include "projects/Permit.hpp"

bool Permit::is_valid(int day) const {
    return !revoked && day >= issued_day && day <= issued_day + valid_days;
}

void Permit::revoke() {
    revoked = true;
}

void Permit::extend(int days) {
    valid_days += days;
}
