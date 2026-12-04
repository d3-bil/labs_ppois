#pragma once
/// Проекты, здания, чертежи, задачи.
#include <algorithm>
#include <map>
#include <optional>
#include <string>
#include <vector>
#include "constants.hpp"
#include "equipment.hpp"
#include "exceptions.hpp"
#include "materials.hpp"
#include "people.hpp"

namespace construction {

struct Blueprint {
    std::string title;
    double area = 0.0;
    int floors = 1;
    int version = 1;
    bool approved = false;

    void approve() { approved = true; }
    void revise() {
        ++version;
        approved = false;
    }
    double volume(double floor_height = constants::kDefaultFloorHeightMeters) const { return area * floors * floor_height; }
};

struct Architect : Employee {
    std::string style;
    std::vector<Blueprint> blueprints;

    Blueprint create_blueprint(const std::string& title, double area, int floors) {
        if (area <= 0 || floors <= 0) throw InvalidProjectDataException("Площадь и этажи должны быть > 0");
        Blueprint blueprint;
        blueprint.title = title;
        blueprint.area = area;
        blueprint.floors = floors;
        blueprints.push_back(blueprint);
        return blueprint;
    }
    void revise_blueprint(Blueprint& blueprint) { blueprint.revise(); }
    int count_approved() const {
        auto is_approved = [](const Blueprint& blueprint) { return blueprint.approved; };
        return static_cast<int>(std::count_if(blueprints.begin(), blueprints.end(), is_approved));
    }
};

struct Engineer : Employee {
    std::string specialization;
    std::string license_number;
    int max_floors = constants::kDefaultMaxFloors;

    bool approve_blueprint(Blueprint& blueprint) {
        if (blueprint.floors > max_floors) return false;
        blueprint.approve();
        return true;
    }
    double calc_load(const Blueprint& blueprint) const { return blueprint.volume() * constants::kLoadPerCubicMeter; }
    double estimate_concrete(const Blueprint& blueprint) const {
        return blueprint.volume() * constants::kConcretePerCubicMeter;
    }
};

struct Permit {
    std::string number;
    int issued_day = 0;
    int valid_days = 0;
    std::string authority;
    bool revoked = false;

    bool is_valid(int day) const { return !revoked && day >= issued_day && day <= issued_day + valid_days; }
    void revoke() { revoked = true; }
    void extend(int days) { valid_days += days; }
};

struct Task {
    std::string name;
    int duration_days = 1;
    std::vector<Worker*> assigned;
    double progress = 0.0;
    bool done = false;

    void assign_worker(Worker& worker) {
        worker.assign();
        assigned.push_back(&worker);
    }
    void advance(int days) {
        if (assigned.empty()) throw WorkerNotAvailableException("На задачу не назначены рабочие");
        progress = std::min(1.0, progress + static_cast<double>(days) / duration_days);
        done = progress >= 1.0;
    }
    void finish() {
        for (Worker* worker : assigned) worker->release();
        progress = 1.0;
        done = true;
    }
};

struct Stage {
    std::string name;
    int order = 0;
    std::vector<Task> tasks;

    void add_task(const Task& task) { tasks.push_back(task); }
    double progress() const {
        if (tasks.empty()) return 0.0;
        double sum = 0;
        for (const Task& task : tasks) sum += task.progress;
        return sum / tasks.size();
    }
    bool is_done() const {
        auto is_task_done = [](const Task& task) { return task.done; };
        return !tasks.empty() && std::all_of(tasks.begin(), tasks.end(), is_task_done);
    }
};

struct Site {
    Address address;
    double area = 0.0;
    Foreman* foreman = nullptr;
    std::vector<Equipment*> equipment;

    void add_equipment(Equipment& item) {
        item.reserve();
        equipment.push_back(&item);
    }
    void remove_equipment(Equipment& item) {
        equipment.erase(std::remove(equipment.begin(), equipment.end(), &item), equipment.end());
        item.return_back();
    }
    bool is_staffed() const { return foreman != nullptr && !foreman->team.empty(); }
};

struct Estimate {
    double labor_cost = 0.0;
    double contingency = constants::kDefaultContingency;
    std::string currency = constants::kDefaultCurrency;
    std::map<std::string, double> items;

    void add_item(const Material& material, double quantity) { items[material.name] += material.cost_for(quantity); }
    double total() const {
        double sum = labor_cost;
        for (const auto& entry : items) sum += entry.second;
        return sum;
    }
    double with_contingency() const { return total() * (1 + contingency); }
};

struct Building {
    std::string name;
    int floors = 1;
    double area = 0.0;
    Blueprint blueprint;
    std::vector<Stage> stages;

    void add_stage(const Stage& stage) {
        stages.push_back(stage);
        auto by_order = [](const Stage& left, const Stage& right) { return left.order < right.order; };
        std::sort(stages.begin(), stages.end(), by_order);
    }
    double total_progress() const {
        if (stages.empty()) return 0.0;
        double sum = 0;
        for (const Stage& stage : stages) sum += stage.progress();
        return sum / stages.size();
    }
    bool is_finished() const {
        auto is_stage_done = [](const Stage& stage) { return stage.is_done(); };
        return !stages.empty() && std::all_of(stages.begin(), stages.end(), is_stage_done);
    }
};

struct Project {
    std::string name;
    Client* client = nullptr;
    Site* site = nullptr;
    Permit permit;
    double budget = 0.0;
    int deadline_day = 0;
    double spent = 0.0;
    std::optional<int> started_day;
    std::vector<Building*> buildings;

    void start(int day) {
        if (!permit.is_valid(day)) throw InvalidPermitException("Разрешение недействительно");
        started_day = day;
        ++client->projects_count;
    }
    void spend(double amount) {
        if (spent + amount > budget) throw BudgetExceededException("Бюджет " + name + " превышен");
        spent += amount;
    }
    void add_building(Building& building) { buildings.push_back(&building); }
    bool is_finished() const {
        auto is_building_done = [](const Building* building) { return building->is_finished(); };
        return !buildings.empty() && std::all_of(buildings.begin(), buildings.end(), is_building_done);
    }
    void check_deadline(int day) const {
        if (day > deadline_day && !is_finished()) throw DeadlineMissedException("Срок проекта " + name + " сорван");
    }
};

}  // namespace construction
