#include <cstddef>
#include <deque>
#include <iostream>
#include <stdexcept>
#include <string>

#include "company/ConstructionCompany.hpp"
#include "core/Exceptions.hpp"
#include "customer/Client.hpp"
#include "finance/BankAccount.hpp"
#include "finance/Contract.hpp"
#include "finance/Invoice.hpp"
#include "finance/Payment.hpp"
#include "materials/Material.hpp"
#include "materials/StockItem.hpp"
#include "materials/Warehouse.hpp"
#include "projects/Project.hpp"
#include "projects/Site.hpp"
#include "staff/Accountant.hpp"
#include "staff/Foreman.hpp"
#include "staff/HRManager.hpp"
#include "staff/Worker.hpp"

namespace {

constexpr double kWarehouseCapacity = 100000.0;
constexpr double kDefaultWeightPerUnit = 1.0;
constexpr int kPermitValidDays = 365;
constexpr int kDefaultDeadlineDay = 365;
constexpr int kInvoiceDueDay = 30;
constexpr const char* kCompanyName = "Stroy Company";
constexpr const char* kCompanyAccountNumber = "NO-0001";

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

CompanyApp::CompanyApp(std::istream& input, std::ostream& output) : input_(input), output_(output) {
    company_.name = kCompanyName;
    company_.hr = &hr_;
    company_.accountant = &accountant_;
    company_.warehouse = &warehouse_;
    company_.account = &company_account_;
    company_account_.number = kCompanyAccountNumber;
    company_account_.owner = kCompanyName;
    warehouse_.capacity = kWarehouseCapacity;
    accountant_.accounts.push_back(&company_account_);
}

void CompanyApp::run() {
    bool running = true;
    while (running) {
        print_menu();
        MenuChoice choice = read_choice();
        running = execute(choice);
    }
}

bool CompanyApp::execute(MenuChoice choice) {
    if (choice == MenuChoice::Exit) return false;
    try {
        dispatch(choice);
    } catch (const ConstructionException& error) {
        output_ << "Ошибка: " << error.what() << "\n";
    }
    return true;
}

void CompanyApp::print_menu() {
    output_ << "\n=== " << company_.name << " ===\n"
            << "1. Нанять рабочего\n2. Назначить рабочего прорабу\n3. Создать проект\n"
            << "4. Начать проект\n5. Потратить бюджет проекта\n6. Принять материал на склад\n"
            << "7. Выдать материал со склада\n8. Принять оплату по проекту\n9. Отчёт\n0. Выход\n";
}

MenuChoice CompanyApp::read_choice() {
    std::string line = prompt("Выбор");
    if (!input_) return MenuChoice::Exit;
    try {
        int number = std::stoi(line);
        bool in_range = number >= 0 && number < static_cast<int>(MenuChoice::Count);
        if (in_range) return static_cast<MenuChoice>(number);
    } catch (const std::exception&) {
        output_ << "Нужно ввести номер пункта\n";
        return MenuChoice::Count;
    }
    return MenuChoice::Count;
}

void CompanyApp::dispatch(MenuChoice choice) {
    switch (choice) {
        case MenuChoice::HireWorker: hire_worker(); break;
        case MenuChoice::AssignWorker: assign_worker(); break;
        case MenuChoice::CreateProject: create_project(); break;
        case MenuChoice::StartProject: start_project(); break;
        case MenuChoice::SpendBudget: spend_budget(); break;
        case MenuChoice::ReceiveMaterial: receive_material(); break;
        case MenuChoice::IssueMaterial: issue_material(); break;
        case MenuChoice::ReceivePayment: receive_payment(); break;
        case MenuChoice::Report: report(); break;
        default: output_ << "Неизвестный пункт меню\n"; break;
    }
}

void CompanyApp::hire_worker() {
    Worker worker;
    worker.first_name = prompt("Имя");
    worker.last_name = prompt("Фамилия");
    worker.trade = prompt("Специальность");
    worker.hourly_rate = prompt_number("Ставка в час");
    worker.employee_id = static_cast<int>(workers_.size()) + 1;
    worker.check_rate();
    workers_.push_back(worker);
    company_.hire_worker(workers_.back());
    output_ << "Нанят: " << worker.full_name() << ", номер " << worker.employee_id << "\n";
}

void CompanyApp::assign_worker() {
    std::size_t index = read_worker_index();
    foreman_.add_worker(workers_[index]);
    output_ << "Рабочий " << workers_[index].full_name() << " в бригаде прораба\n";
}

void CompanyApp::create_project() {
    ProjectData data;
    data.name = prompt("Название проекта");
    data.client_name = prompt("Имя клиента");
    data.client_balance = prompt_number("Баланс клиента");
    data.budget = prompt_number("Бюджет проекта");
    ProjectRecord& record = records_.emplace_back();
    fill_record(record, data);
    company_.add_project(record.project);
    output_ << "Проект создан: " << data.name << "\n";
}

void CompanyApp::start_project() {
    Project& project = company_.find_project(prompt("Название проекта"));
    int day = static_cast<int>(prompt_number("День начала"));
    project.start(day);
    output_ << "Проект " << project.name << " начат\n";
}

void CompanyApp::spend_budget() {
    Project& project = company_.find_project(prompt("Название проекта"));
    double amount = prompt_number("Сумма расхода");
    project.spend(amount);
    output_ << "Потрачено " << project.spent << " из " << project.budget << "\n";
}

void CompanyApp::receive_material() {
    Material material;
    material.name = prompt("Материал");
    material.price_per_unit = prompt_number("Цена за единицу");
    material.weight_per_unit = kDefaultWeightPerUnit;
    double quantity = prompt_number("Количество");
    warehouse_.receive(material, quantity);
    output_ << "Принято на склад: " << material.name << " x " << quantity << "\n";
}

void CompanyApp::issue_material() {
    Material material;
    material.name = prompt("Материал");
    double quantity = prompt_number("Количество");
    warehouse_.issue(material, quantity);
    output_ << "Выдано со склада: " << material.name << " x " << quantity << "\n";
}

void CompanyApp::receive_payment() {
    ProjectRecord& record = find_record(prompt("Название проекта"));
    double amount = prompt_number("Сумма оплаты");
    std::string number = "INV-" + std::to_string(++invoice_counter_);
    Invoice invoice = accountant_.issue_invoice(record.contract, number, kInvoiceDueDay);
    Payment payment;
    payment.invoice = &invoice;
    payment.payer_account = &record.client_account;
    payment.receiver_account = &company_account_;
    payment.amount = amount;
    company_.receive_payment(payment);
    output_ << "Счёт " << number << (invoice.paid ? " оплачен полностью\n" : " оплачен частично\n");
}

void CompanyApp::report() {
    output_ << "Рабочих: " << workers_.size() << "\n"
            << "Баланс компании: " << company_account_.balance << "\n"
            << "Суммарный бюджет проектов: " << company_.total_budget() << "\n";
    for (const ProjectRecord& record : records_) {
        output_ << "Проект " << record.project.name << ": " << record.project.spent << " / " << record.project.budget << "\n";
    }
    for (const StockItem& item : warehouse_.items) {
        output_ << "Склад: " << item.material.name << " = " << item.quantity << "\n";
    }
}

void CompanyApp::fill_record(ProjectRecord& record, const ProjectData& data) {
    record.client.first_name = data.client_name;
    record.client_account.owner = data.client_name;
    record.client_account.balance = data.client_balance;
    record.site.foreman = &foreman_;
    record.project.name = data.name;
    record.project.client = &record.client;
    record.project.site = &record.site;
    record.project.budget = data.budget;
    record.project.deadline_day = kDefaultDeadlineDay;
    record.project.permit.valid_days = kPermitValidDays;
    record.contract.number = "C-" + data.name;
    record.contract.client = &record.client;
    record.contract.project = &record.project;
    record.contract.amount = data.budget;
    record.contract.sign(0);
}

ProjectRecord& CompanyApp::find_record(const std::string& project_name) {
    for (ProjectRecord& record : records_) {
        if (record.project.name == project_name) return record;
    }
    throw ProjectNotFoundException("Проект " + project_name + " не найден");
}

std::size_t CompanyApp::read_worker_index() {
    double number = prompt_number("Номер рабочего");
    if (number < 1 || number > static_cast<double>(workers_.size())) {
        throw WorkerNotAvailableException("Нет рабочего с таким номером");
    }
    return static_cast<std::size_t>(number) - 1;
}

std::string CompanyApp::prompt(const std::string& label) {
    output_ << label << ": ";
    std::string line;
    std::getline(input_, line);
    return line;
}

double CompanyApp::prompt_number(const std::string& label) {
    std::string text = prompt(label);
    try {
        return std::stod(text);
    } catch (const std::exception&) {
        throw InvalidProjectDataException("Ожидалось число, получено: " + text);
    }
}

}  // namespace

int main() {
    CompanyApp app(std::cin, std::cout);
    app.run();
    return 0;
}
