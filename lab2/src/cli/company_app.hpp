#pragma once
#include <cstddef>
#include <deque>
#include <iosfwd>
#include <string>
#include "construction/company.hpp"

namespace construction::cli {

/// Пункты меню; нумерация идёт подряд с нуля, Count нужен только для проверки диапазона.
enum class MenuChoice {
    Exit,
    HireWorker,
    AssignWorker,
    CreateProject,
    StartProject,
    SpendBudget,
    ReceiveMaterial,
    IssueMaterial,
    ReceivePayment,
    Report,
    Count
};

/// Всё, что относится к одному проекту; хранится в deque, чтобы адреса не менялись.
struct ProjectRecord {
    Client client;
    BankAccount client_account;
    Site site;
    Project project;
    Contract contract;
};

struct ProjectData {
    std::string name;
    std::string client_name;
    double client_balance = 0.0;
    double budget = 0.0;
};

class CompanyApp {
public:
    CompanyApp(std::istream& input, std::ostream& output);
    CompanyApp(const CompanyApp&) = delete;
    CompanyApp& operator=(const CompanyApp&) = delete;

    void run();
    bool execute(MenuChoice choice);

private:
    void print_menu();
    MenuChoice read_choice();
    void dispatch(MenuChoice choice);

    void hire_worker();
    void assign_worker();
    void create_project();
    void start_project();
    void spend_budget();
    void receive_material();
    void issue_material();
    void receive_payment();
    void report();

    void fill_record(ProjectRecord& record, const ProjectData& data);
    ProjectRecord& find_record(const std::string& project_name);
    std::size_t read_worker_index();
    std::string prompt(const std::string& label);
    double prompt_number(const std::string& label);

    std::istream& input_;
    std::ostream& output_;
    std::deque<Worker> workers_;
    std::deque<ProjectRecord> records_;
    Foreman foreman_;
    HRManager hr_;
    Accountant accountant_;
    Warehouse warehouse_;
    BankAccount company_account_;
    ConstructionCompany company_;
    int invoice_counter_ = 0;
};

}  // namespace construction::cli
