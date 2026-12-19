#include "staff/Employee.hpp"

#include "core/Constants.hpp"
#include "core/Exceptions.hpp"

void Employee::validate() const {
    if (base_salary < 0) throw InvalidWorkerDataException("Зарплата не может быть отрицательной");
}

int Employee::years_of_service(int year) const {
    return year - hired_year;
}

void Employee::raise_salary(double percent) {
    if (percent <= 0) throw InvalidWorkerDataException("Процент должен быть положительным");
    base_salary *= 1 + percent / constants::kPercentBase;
}

void Employee::dismiss() {
    active = false;
}
