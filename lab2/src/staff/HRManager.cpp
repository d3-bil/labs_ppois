#include "staff/HRManager.hpp"

#include <algorithm>

void HRManager::hire(Employee& employee) {
    employee.active = true;
    employees.push_back(&employee);
    vacancies = std::max(0, vacancies - 1);
}

void HRManager::fire(Employee& employee) {
    employee.dismiss();
    employees.erase(std::remove(employees.begin(), employees.end(), &employee), employees.end());
    ++vacancies;
}

double HRManager::average_salary() const {
    if (employees.empty()) return 0.0;
    double sum = 0;
    for (const Employee* employee : employees) sum += employee->base_salary;
    return sum / employees.size();
}
