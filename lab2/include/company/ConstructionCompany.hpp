#pragma once

#include <string>
#include <vector>

#include "finance/BankAccount.hpp"
#include "finance/Payment.hpp"
#include "materials/Warehouse.hpp"
#include "projects/Project.hpp"
#include "staff/Accountant.hpp"
#include "staff/HRManager.hpp"
#include "staff/Worker.hpp"

struct ConstructionCompany {
    std::string name;
    HRManager* hr = nullptr;
    Accountant* accountant = nullptr;
    Warehouse* warehouse = nullptr;
    BankAccount* account = nullptr;
    std::vector<Project*> projects;

    void add_project(Project& project);
    Project& find_project(const std::string& project_name);
    void hire_worker(Worker& worker);
    void receive_payment(Payment& payment);
    double total_budget() const;
};
