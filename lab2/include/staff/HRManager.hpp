#pragma once

#include <vector>

#include "staff/Employee.hpp"

struct HRManager : Employee {
    std::vector<Employee*> employees;
    int vacancies = 0;

    void hire(Employee& employee);
    void fire(Employee& employee);
    double average_salary() const;
};
