#pragma once
#include "test_framework.hpp"
#include "test_helpers.hpp"

using namespace helpers;

TEST(Finance_BankAccount) {
    BankAccount source;
    BankAccount target;
    source.deposit(100);
    source.transfer(target, 30);
    CHECK_NEAR(source.balance, 70.0);
    CHECK_NEAR(target.balance, 30.0);
    CHECK_THROWS(InsufficientFundsException, source.withdraw(1000));
}

TEST(Finance_ContractInvoicePayment) {
    World world;
    Contract contract;
    contract.client = &world.client;
    contract.project = &world.project;
    contract.amount = 1000;
    CHECK(!contract.is_signed());
    contract.sign(5);
    CHECK(contract.is_signed());
    CHECK_NEAR(contract.penalty(10), 10.0);
    CHECK_NEAR(contract.penalty(-5), 0.0);
    Contract empty;
    CHECK_THROWS(InvalidProjectDataException, empty.sign(1));

    Accountant accountant = make_person<Accountant>("Alma");
    Invoice invoice = accountant.issue_invoice(contract, "INV-1", 30);
    CHECK_NEAR(invoice.amount, 1000.0);
    CHECK(!invoice.is_overdue(10));
    CHECK(invoice.is_overdue(40));
    CHECK_NEAR(invoice.with_penalty(40), 1010.0);

    BankAccount payer;
    BankAccount receiver;
    payer.deposit(1000);
    Payment payment;
    payment.invoice = &invoice;
    payment.payer_account = &payer;
    payment.receiver_account = &receiver;
    payment.amount = 1000;
    payment.execute();
    CHECK(invoice.paid);
    CHECK(!invoice.is_overdue(40));
    payment.refund();
    CHECK(!invoice.paid);
    CHECK_NEAR(payer.balance, 1000.0);
}

TEST(Finance_PartialPayment) {
    Contract contract;
    contract.amount = 1000;
    Invoice invoice;
    invoice.contract = &contract;
    invoice.amount = 1000;
    BankAccount payer;
    BankAccount receiver;
    payer.deposit(500);
    Payment payment;
    payment.invoice = &invoice;
    payment.payer_account = &payer;
    payment.receiver_account = &receiver;
    payment.amount = 500;
    payment.execute();
    CHECK(!invoice.paid);
    invoice.mark_paid();
    CHECK(invoice.paid);
}

TEST(Finance_Budget) {
    World world;
    Budget budget;
    budget.project = &world.project;
    budget.planned = 100;
    budget.allocate(60);
    CHECK_NEAR(budget.remaining(), 40.0);
    CHECK_THROWS(BudgetExceededException, budget.allocate(50));
    CHECK(!budget.is_exceeded());
    world.project.spent = 500;
    CHECK(budget.is_exceeded());
}

TEST(Finance_SalaryAndTax) {
    Worker worker = make_worker();
    Salary salary;
    salary.employee = &worker;
    salary.apply_bonus(200);
    CHECK_NEAR(salary.gross(), 1200.0);
    CHECK_NEAR(salary.net(), 900.0);
    TaxCalculator tax;
    CHECK_NEAR(tax.vat(100), 25.0);
    CHECK_NEAR(tax.income_tax(100), 22.0);
    CHECK_NEAR(tax.income_tax(-100), 0.0);
    CHECK_NEAR(tax.total_tax(100, 100), 47.0);
}

TEST(Finance_ExpenseTracker) {
    ExpenseTracker tracker;
    tracker.limit = 100;
    tracker.add_expense("fuel", 60);
    tracker.add_expense("fuel", 20);
    CHECK_NEAR(tracker.total(), 80.0);
    CHECK_NEAR(tracker.by_category("fuel"), 80.0);
    CHECK_NEAR(tracker.by_category("none"), 0.0);
    CHECK(!tracker.is_over_limit());
    tracker.add_expense("tools", 50);
    CHECK(tracker.is_over_limit());
}

TEST(Finance_Accountant) {
    Accountant accountant = make_person<Accountant>("Alma");
    BankAccount account;
    account.deposit(2000);
    accountant.accounts.push_back(&account);
    CHECK_NEAR(accountant.total_balance(), 2000.0);
    Worker worker = make_worker();
    Salary salary;
    salary.employee = &worker;
    accountant.pay_salary(salary, account);
    CHECK_NEAR(account.balance, 1250.0);
}

TEST(Safety_TrainingAndInsurance) {
    SafetyTraining training;
    Worker worker = make_worker();
    CHECK(!training.is_attended(worker));
    training.enroll(worker);
    training.enroll(worker);
    CHECK_EQ(training.participants.size(), static_cast<std::size_t>(1));
    Insurance insurance;
    insurance.coverage = 500;
    insurance.valid_until = 100;
    CHECK(insurance.is_active(50));
    CHECK_NEAR(insurance.claim(300, 50), 300.0);
    CHECK_NEAR(insurance.claim(900, 50), 500.0);
    CHECK_THROWS(SafetyViolationException, insurance.claim(1, 200));
    insurance.renew(200);
    CHECK(insurance.is_active(200));
}

TEST(Safety_IncidentAndInspector) {
    World world;
    SafetyInspector inspector = make_person<SafetyInspector>("Ingrid");
    CHECK_THROWS(SafetyViolationException, inspector.inspect(world.site));
    IncidentReport report = inspector.issue_report(world.site, "Fall", 2, 7);
    CHECK(!report.is_serious());
    CHECK(!report.has_victim());
    report.escalate();
    CHECK(report.is_serious());
    for (int step = 0; step < 10; ++step) report.escalate();
    CHECK_EQ(report.severity, 5);
    Worker worker = make_worker();
    report.injured = &worker;
    CHECK(report.has_victim());
}

TEST(Safety_Inspection) {
    World world;
    SafetyInspector inspector = make_person<SafetyInspector>("Ingrid");
    Inspection inspection;
    inspection.project = &world.project;
    inspection.inspector = &inspector;
    CHECK_THROWS(SafetyViolationException, inspection.conduct());
    Worker worker = make_worker();
    world.foreman.add_worker(worker);
    inspection.conduct();
    CHECK(inspection.passed);
    inspection.fail();
    CHECK(!inspection.passed);
}

TEST(Safety_QualityAndWarranty) {
    QualityCheck check;
    check.score = 80;
    CHECK(check.is_acceptable());
    CHECK_EQ(check.evaluate(), std::string("OK"));
    check.score = 10;
    CHECK_EQ(check.evaluate(), std::string("FAIL"));
    Warranty warranty;
    warranty.years = 1;
    warranty.covered_items.push_back("roof");
    CHECK(warranty.is_valid(300));
    CHECK(!warranty.is_valid(400));
    warranty.extend(1);
    CHECK(warranty.is_valid(400));
    CHECK(warranty.covers("roof"));
    CHECK(!warranty.covers("walls"));
}

TEST(Company_ScheduleTimesheetNotification) {
    WorkSchedule schedule;
    Worker worker = make_worker();
    schedule.add_shift(1, worker);
    schedule.add_shift(1, worker);
    CHECK_EQ(schedule.workers_on(1).size(), static_cast<std::size_t>(2));
    CHECK(schedule.workers_on(2).empty());
    CHECK_NEAR(schedule.total_hours(), 16.0);

    Timesheet sheet;
    sheet.log(1, 10);
    sheet.log(2, 6);
    CHECK_NEAR(sheet.total_hours(), 16.0);
    CHECK_NEAR(sheet.overtime(), 2.0);
    CHECK_THROWS(InvalidWorkerDataException, sheet.log(3, 30));
    CHECK_THROWS(InvalidWorkerDataException, sheet.log(3, -1));

    Person person = make_person<Person>("Anna");
    Notification notification;
    notification.recipient = &person;
    notification.text = "Hello";
    CHECK_EQ(notification.send(), std::string("Для Anna Test: Hello"));
    notification.mark_read();
    CHECK(notification.read);
}

TEST(Company_Company) {
    World world;
    ConstructionCompany company;
    HRManager hr = make_person<HRManager>("Hanna");
    company.hr = &hr;
    company.add_project(world.project);
    CHECK_EQ(&company.find_project("House"), &world.project);
    CHECK_THROWS(ProjectNotFoundException, company.find_project("Unknown"));
    CHECK_NEAR(company.total_budget(), 1000.0);
    Worker worker = make_worker();
    company.hire_worker(worker);
    CHECK_EQ(hr.employees.size(), static_cast<std::size_t>(1));
}

TEST(Company_ReceivePayment) {
    ConstructionCompany company;
    Contract contract;
    contract.amount = 100;
    Invoice invoice;
    invoice.contract = &contract;
    invoice.amount = 100;
    BankAccount payer;
    BankAccount receiver;
    payer.deposit(100);
    Payment payment;
    payment.invoice = &invoice;
    payment.payer_account = &payer;
    payment.receiver_account = &receiver;
    payment.amount = 100;
    company.receive_payment(payment);
    CHECK_NEAR(receiver.balance, 100.0);
}

TEST(Exceptions_Hierarchy) {
    CHECK_THROWS(ConstructionException, throw InsufficientFundsException("x"));
    CHECK_THROWS(ConstructionException, throw DeadlineMissedException("x"));
}
