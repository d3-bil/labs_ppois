#pragma once

#include <string>

#include "core/Person.hpp"

struct Employee : Person {
    int employee_id = 0;
    std::string position;
    double base_salary = 0.0;
    int hired_year = 0;
    bool active = true;

    void validate() const;
    int years_of_service(int year) const;
    void raise_salary(double percent);
    void dismiss();
};
