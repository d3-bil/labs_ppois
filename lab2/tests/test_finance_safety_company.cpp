#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "test_support.hpp"

using namespace support;

TEST_CASE("Finance_BankAccount", "[finance]") {
    BankAccount source;
    BankAccount target;
    source.deposit(100);
    source.transfer(target, 30);
    CHECK((source.balance) == Catch::Approx(70.0));
    CHECK((target.balance) == Catch::Approx(30.0));
    CHECK_THROWS_AS(source.withdraw(1000), InsufficientFundsException);
}

TEST_CASE("Finance_ContractInvoicePayment", "[finance]") {
    World world;
    Contract contract;
    contract.client = &world.client;
    contract.project = &world.project;
    contract.amount = 1000;
    CHECK(!contract.is_signed());
    contract.sign(5);
    CHECK(contract.is_signed());
    CHECK((contract.penalty(10)) == Catch::Approx(10.0));
    CHECK((contract.penalty(-5)) == Catch::Approx(0.0));
    Contract empty;
    CHECK_THROWS_AS(empty.sign(1), InvalidProjectDataException);

    Accountant accountant = make_person<Accountant>("Alma");
    Invoice invoice = accountant.issue_invoice(contract, "INV-1", 30);
    CHECK((invoice.amount) == Catch::Approx(1000.0));
    CHECK(!invoice.is_overdue(10));
    CHECK(invoice.is_overdue(40));
    CHECK((invoice.with_penalty(40)) == Catch::Approx(1010.0));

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
    CHECK((payer.balance) == Catch::Approx(1000.0));
}

TEST_CASE("Finance_PartialPayment", "[finance]") {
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

TEST_CASE("Finance_Budget", "[finance]") {
    World world;
    Budget budget;
    budget.project = &world.project;
    budget.planned = 100;
    budget.allocate(60);
    CHECK((budget.remaining()) == Catch::Approx(40.0));
    CHECK_THROWS_AS(budget.allocate(50), BudgetExceededException);
    CHECK(!budget.is_exceeded());
    world.project.spent = 500;
    CHECK(budget.is_exceeded());
}

TEST_CASE("Finance_SalaryAndTax", "[finance]") {
    Worker worker = make_worker();
    Salary salary;
    salary.employee = &worker;
    salary.apply_bonus(200);
    CHECK((salary.gross()) == Catch::Approx(1200.0));
    CHECK((salary.net()) == Catch::Approx(900.0));
    TaxCalculator tax;
    CHECK((tax.vat(100)) == Catch::Approx(25.0));
    CHECK((tax.income_tax(100)) == Catch::Approx(22.0));
    CHECK((tax.income_tax(-100)) == Catch::Approx(0.0));
    CHECK((tax.total_tax(100, 100)) == Catch::Approx(47.0));
}

TEST_CASE("Finance_ExpenseTracker", "[finance]") {
    ExpenseTracker tracker;
    tracker.limit = 100;
    tracker.add_expense("fuel", 60);
    tracker.add_expense("fuel", 20);
    CHECK((tracker.total()) == Catch::Approx(80.0));
    CHECK((tracker.by_category("fuel")) == Catch::Approx(80.0));
    CHECK((tracker.by_category("none")) == Catch::Approx(0.0));
    CHECK(!tracker.is_over_limit());
    tracker.add_expense("tools", 50);
    CHECK(tracker.is_over_limit());
}

TEST_CASE("Finance_Accountant", "[finance]") {
    Accountant accountant = make_person<Accountant>("Alma");
    BankAccount account;
    account.deposit(2000);
    accountant.accounts.push_back(&account);
    CHECK((accountant.total_balance()) == Catch::Approx(2000.0));
    Worker worker = make_worker();
    Salary salary;
    salary.employee = &worker;
    accountant.pay_salary(salary, account);
    CHECK((account.balance) == Catch::Approx(1250.0));
}

TEST_CASE("Safety_TrainingAndInsurance", "[safety]") {
    SafetyTraining training;
    Worker worker = make_worker();
    CHECK(!training.is_attended(worker));
    training.enroll(worker);
    training.enroll(worker);
    CHECK((training.participants.size()) == (static_cast<std::size_t>(1)));
    Insurance insurance;
    insurance.coverage = 500;
    insurance.valid_until = 100;
    CHECK(insurance.is_active(50));
    CHECK((insurance.claim(300, 50)) == Catch::Approx(300.0));
    CHECK((insurance.claim(900, 50)) == Catch::Approx(500.0));
    CHECK_THROWS_AS(insurance.claim(1, 200), SafetyViolationException);
    insurance.renew(200);
    CHECK(insurance.is_active(200));
}

TEST_CASE("Safety_IncidentAndInspector", "[safety]") {
    World world;
    SafetyInspector inspector = make_person<SafetyInspector>("Ingrid");
    CHECK_THROWS_AS(inspector.inspect(world.site), SafetyViolationException);
    IncidentReport report = inspector.issue_report(world.site, "Fall", 2, 7);
    CHECK(!report.is_serious());
    CHECK(!report.has_victim());
    report.escalate();
    CHECK(report.is_serious());
    for (int step = 0; step < 10; ++step) report.escalate();
    CHECK((report.severity) == (5));
    Worker worker = make_worker();
    report.injured = &worker;
    CHECK(report.has_victim());
}

TEST_CASE("Safety_Inspection", "[safety]") {
    World world;
    SafetyInspector inspector = make_person<SafetyInspector>("Ingrid");
    Inspection inspection;
    inspection.project = &world.project;
    inspection.inspector = &inspector;
    CHECK_THROWS_AS(inspection.conduct(), SafetyViolationException);
    Worker worker = make_worker();
    world.foreman.add_worker(worker);
    inspection.conduct();
    CHECK(inspection.passed);
    inspection.fail();
    CHECK(!inspection.passed);
}

TEST_CASE("Safety_QualityAndWarranty", "[safety]") {
    QualityCheck check;
    check.score = 80;
    CHECK(check.is_acceptable());
    CHECK((check.evaluate()) == (std::string("OK")));
    check.score = 10;
    CHECK((check.evaluate()) == (std::string("FAIL")));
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

TEST_CASE("Company_ScheduleTimesheetNotification", "[company]") {
    WorkSchedule schedule;
    Worker worker = make_worker();
    schedule.add_shift(1, worker);
    schedule.add_shift(1, worker);
    CHECK((schedule.workers_on(1).size()) == (static_cast<std::size_t>(2)));
    CHECK(schedule.workers_on(2).empty());
    CHECK((schedule.total_hours()) == Catch::Approx(16.0));

    Timesheet sheet;
    sheet.log(1, 10);
    sheet.log(2, 6);
    CHECK((sheet.total_hours()) == Catch::Approx(16.0));
    CHECK((sheet.overtime()) == Catch::Approx(2.0));
    CHECK_THROWS_AS(sheet.log(3, 30), InvalidWorkerDataException);
    CHECK_THROWS_AS(sheet.log(3, -1), InvalidWorkerDataException);

    Person person = make_person<Person>("Anna");
    Notification notification;
    notification.recipient = &person;
    notification.text = "Hello";
    CHECK((notification.send()) == (std::string("Для Anna Test: Hello")));
    notification.mark_read();
    CHECK(notification.read);
}

TEST_CASE("Company_Company", "[company]") {
    World world;
    ConstructionCompany company;
    HRManager hr = make_person<HRManager>("Hanna");
    company.hr = &hr;
    company.add_project(world.project);
    CHECK((&company.find_project("House")) == (&world.project));
    CHECK_THROWS_AS(company.find_project("Unknown"), ProjectNotFoundException);
    CHECK((company.total_budget()) == Catch::Approx(1000.0));
    Worker worker = make_worker();
    company.hire_worker(worker);
    CHECK((hr.employees.size()) == (static_cast<std::size_t>(1)));
}

TEST_CASE("Company_ReceivePayment", "[company]") {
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
    CHECK((receiver.balance) == Catch::Approx(100.0));
}

TEST_CASE("Exceptions_Hierarchy", "[exceptions]") {
    CHECK_THROWS_AS(throw InsufficientFundsException("x"), ConstructionException);
    CHECK_THROWS_AS(throw DeadlineMissedException("x"), ConstructionException);
}
