#include "company/ConstructionCompany.hpp"

#include "core/Exceptions.hpp"

void ConstructionCompany::add_project(Project& project) {
    projects.push_back(&project);
}

Project& ConstructionCompany::find_project(const std::string& project_name) {
    for (Project* project : projects) {
        if (project->name == project_name) return *project;
    }
    throw ProjectNotFoundException("Проект " + project_name + " не найден");
}

void ConstructionCompany::hire_worker(Worker& worker) {
    hr->hire(worker);
}

void ConstructionCompany::receive_payment(Payment& payment) {
    payment.execute();
}

double ConstructionCompany::total_budget() const {
    double sum = 0;
    for (const Project* project : projects) sum += project->budget;
    return sum;
}
