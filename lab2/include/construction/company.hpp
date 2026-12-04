#pragma once
/// Сама компания, расписания, табели, уведомления.
#include <map>
#include <string>
#include <vector>
#include "constants.hpp"
#include "exceptions.hpp"
#include "finance.hpp"
#include "materials.hpp"
#include "people.hpp"
#include "projects.hpp"

namespace construction {

struct WorkSchedule {
    Foreman* foreman = nullptr;
    double hours_per_day = constants::kDefaultWorkdayHours;
    std::map<int, std::vector<Worker*>> shifts;

    void add_shift(int day, Worker& worker) { shifts[day].push_back(&worker); }
    std::vector<Worker*> workers_on(int day) const {
        auto found = shifts.find(day);
        if (found == shifts.end()) return {};
        return found->second;
    }
    double total_hours() const {
        double shift_count = 0;
        for (const auto& entry : shifts) shift_count += entry.second.size();
        return shift_count * hours_per_day;
    }
};

struct Timesheet {
    Worker* worker = nullptr;
    double norm_hours = constants::kDefaultWorkdayHours;
    std::map<int, double> hours;

    void log(int day, double worked_hours) {
        if (worked_hours < 0 || worked_hours > constants::kHoursPerDay) {
            throw InvalidWorkerDataException("Часов в сутках от 0 до 24");
        }
        hours[day] = worked_hours;
    }
    double total_hours() const {
        double sum = 0;
        for (const auto& entry : hours) sum += entry.second;
        return sum;
    }
    double overtime() const {
        double sum = 0;
        for (const auto& entry : hours) sum += std::max(0.0, entry.second - norm_hours);
        return sum;
    }
};

struct Notification {
    Person* recipient = nullptr;
    std::string text;
    int day = 0;
    bool read = false;

    std::string send() const { return "Для " + recipient->full_name() + ": " + text; }
    void mark_read() { read = true; }
};

struct ConstructionCompany {
    std::string name;
    HRManager* hr = nullptr;
    Accountant* accountant = nullptr;
    Warehouse* warehouse = nullptr;
    BankAccount* account = nullptr;
    std::vector<Project*> projects;

    void add_project(Project& project) { projects.push_back(&project); }
    Project& find_project(const std::string& project_name) {
        for (Project* project : projects) {
            if (project->name == project_name) return *project;
        }
        throw ProjectNotFoundException("Проект " + project_name + " не найден");
    }
    void hire_worker(Worker& worker) { hr->hire(worker); }
    void receive_payment(Payment& payment) { payment.execute(); }
    double total_budget() const {
        double sum = 0;
        for (const Project* project : projects) sum += project->budget;
        return sum;
    }
};

}  // namespace construction
