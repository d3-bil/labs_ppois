#pragma once
/// Люди: сотрудники, клиенты, субподрядчики.
#include <algorithm>
#include <cctype>
#include <string>
#include <vector>
#include "constants.hpp"
#include "exceptions.hpp"
#include "utils.hpp"

namespace construction {

struct Address {
    std::string street;
    std::string city;
    std::string postal_code;
    std::string country = constants::kDefaultCountry;

    std::string full() const { return street + ", " + postal_code + " " + city + ", " + country; }
    bool is_in_city(const std::string& city_name) const { return to_lower(city) == to_lower(city_name); }
    bool same_as(const Address& other) const { return full() == other.full(); }
};

struct ContactInfo {
    std::string phone;
    std::string email;
    Address address;

    bool is_valid_email() const {
        std::size_t at_position = email.find('@');
        return at_position != std::string::npos && email.find('.', at_position) != std::string::npos;
    }
    void update_phone(const std::string& new_phone) {
        std::string digits = new_phone;
        if (!digits.empty() && digits.front() == constants::kPlusSign) digits.erase(0, 1);
        auto is_digit = [](unsigned char symbol) { return std::isdigit(symbol) != 0; };
        bool valid = digits.size() >= constants::kMinPhoneDigits && std::all_of(digits.begin(), digits.end(), is_digit);
        if (!valid) throw InvalidWorkerDataException("Некорректный номер телефона");
        phone = new_phone;
    }
    void move(const Address& new_address) { address = new_address; }
};

struct Person {
    std::string first_name;
    std::string last_name;
    int birth_year = 0;
    ContactInfo contact;

    std::string full_name() const { return first_name + " " + last_name; }
    int age(int current_year) const { return current_year - birth_year; }
    bool is_adult(int current_year) const { return age(current_year) >= constants::kAdultAge; }
};

struct Qualification {
    std::string name;
    int level = 1;
    int issued_year = 0;
    int valid_years = 0;

    bool is_valid(int year) const { return year >= issued_year && year <= issued_year + valid_years; }
    int expires_in(int year) const { return std::max(0, issued_year + valid_years - year); }
    void upgrade() { ++level; }
};

struct Employee : Person {
    int employee_id = 0;
    std::string position;
    double base_salary = 0.0;
    int hired_year = 0;
    bool active = true;

    void validate() const {
        if (base_salary < 0) throw InvalidWorkerDataException("Зарплата не может быть отрицательной");
    }
    int years_of_service(int year) const { return year - hired_year; }
    void raise_salary(double percent) {
        if (percent <= 0) throw InvalidWorkerDataException("Процент должен быть положительным");
        base_salary *= 1 + percent / constants::kPercentBase;
    }
    void dismiss() { active = false; }
};

struct Worker : Employee {
    std::string trade;
    double hourly_rate = 0.0;
    bool busy = false;
    std::vector<Qualification> qualifications;

    void check_rate() const {
        if (hourly_rate < 0) throw InvalidWorkerDataException("Ставка не может быть отрицательной");
    }
    void assign() {
        if (busy || !active) throw WorkerNotAvailableException(full_name() + " недоступен");
        busy = true;
    }
    void release() { busy = false; }
    double calc_pay(double hours) const {
        double overtime = std::max(0.0, hours - constants::kStandardMonthlyHours);
        double regular = hours - overtime;
        return regular * hourly_rate + overtime * hourly_rate * constants::kOvertimeMultiplier;
    }
    bool has_qualification(const std::string& qualification_name, int year) const {
        auto matches = [&](const Qualification& qualification) {
            return qualification.name == qualification_name && qualification.is_valid(year);
        };
        return std::any_of(qualifications.begin(), qualifications.end(), matches);
    }
};

struct Foreman : Employee {
    std::vector<Worker*> team;
    double bonus_rate = constants::kDefaultBonusRate;
    std::string site_name;

    void add_worker(Worker& worker) {
        worker.assign();
        team.push_back(&worker);
    }
    void remove_worker(Worker& worker) {
        team.erase(std::remove(team.begin(), team.end(), &worker), team.end());
        worker.release();
    }
    double team_payroll(double hours) const {
        double sum = 0;
        for (const Worker* member : team) sum += member->calc_pay(hours);
        return sum * (1 + bonus_rate);
    }
};

struct HRManager : Employee {
    std::vector<Employee*> employees;
    int vacancies = 0;

    void hire(Employee& employee) {
        employee.active = true;
        employees.push_back(&employee);
        vacancies = std::max(0, vacancies - 1);
    }
    void fire(Employee& employee) {
        employee.dismiss();
        employees.erase(std::remove(employees.begin(), employees.end(), &employee), employees.end());
        ++vacancies;
    }
    double average_salary() const {
        if (employees.empty()) return 0.0;
        double sum = 0;
        for (const Employee* employee : employees) sum += employee->base_salary;
        return sum / employees.size();
    }
};

struct Client : Person {
    int client_id = 0;
    double balance = 0.0;
    int projects_count = 0;

    void deposit(double amount) { balance += amount; }
    void pay(double amount) {
        if (amount > balance) throw InsufficientFundsException("У клиента не хватает денег");
        balance -= amount;
    }
    bool is_vip() const { return projects_count >= constants::kVipProjectsCount; }
};

struct Subcontractor {
    std::string name;
    std::string speciality;
    double rate_per_day = 0.0;
    ContactInfo contact;
    int booked_days = 0;

    double cost_for(int days) const { return rate_per_day * days; }
    void book(int days) {
        if (booked_days + days > constants::kMaxBookedDays) throw WorkerNotAvailableException(name + " занят");
        booked_days += days;
    }
    int free_days() const { return constants::kMaxBookedDays - booked_days; }
};

}  // namespace construction
