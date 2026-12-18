#include "core/Person.hpp"

#include "core/Constants.hpp"

std::string Person::full_name() const {
    return first_name + " " + last_name;
}

int Person::age(int current_year) const {
    return current_year - birth_year;
}

bool Person::is_adult(int current_year) const {
    return age(current_year) >= constants::kAdultAge;
}
