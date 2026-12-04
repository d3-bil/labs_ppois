#pragma once
#include "test_framework.hpp"
#include "test_helpers.hpp"

using namespace helpers;

TEST(People_Address) {
    Address address = make_address();
    CHECK_EQ(address.full(), std::string("Storgata 1, 3210 Sandefjord, Norway"));
    CHECK(address.is_in_city("SANDEFJORD"));
    CHECK(!address.is_in_city("Oslo"));
    Address other = address;
    CHECK(address.same_as(other));
    other.street = "Other";
    CHECK(!address.same_as(other));
}

TEST(People_ContactInfo) {
    ContactInfo contact = make_contact();
    CHECK(contact.is_valid_email());
    contact.email = "broken";
    CHECK(!contact.is_valid_email());
    contact.update_phone("+4799999999");
    CHECK_EQ(contact.phone, std::string("+4799999999"));
    contact.update_phone("12345678");
    CHECK_THROWS(InvalidWorkerDataException, contact.update_phone("12ab"));
    CHECK_THROWS(InvalidWorkerDataException, contact.update_phone("123"));
    Address new_address = make_address();
    new_address.city = "Oslo";
    contact.move(new_address);
    CHECK_EQ(contact.address.city, std::string("Oslo"));
}

TEST(People_Person) {
    Person person = make_person<Person>("Anna");
    CHECK_EQ(person.full_name(), std::string("Anna Test"));
    CHECK_EQ(person.age(2020), 30);
    CHECK(person.is_adult(2020));
    CHECK(!person.is_adult(2000));
}

TEST(People_Qualification) {
    Qualification qualification;
    qualification.name = "Welding";
    qualification.issued_year = 2020;
    qualification.valid_years = 5;
    CHECK(qualification.is_valid(2022));
    CHECK(!qualification.is_valid(2030));
    CHECK_EQ(qualification.expires_in(2022), 3);
    CHECK_EQ(qualification.expires_in(2030), 0);
    qualification.upgrade();
    CHECK_EQ(qualification.level, 2);
}

TEST(People_Employee) {
    Worker employee = make_worker();
    employee.validate();
    CHECK_EQ(employee.years_of_service(2025), 5);
    employee.raise_salary(10);
    CHECK_NEAR(employee.base_salary, 1100.0);
    CHECK_THROWS(InvalidWorkerDataException, employee.raise_salary(0));
    employee.base_salary = -1;
    CHECK_THROWS(InvalidWorkerDataException, employee.validate());
    employee.dismiss();
    CHECK(!employee.active);
}

TEST(People_Worker) {
    Worker worker = make_worker();
    worker.check_rate();
    worker.assign();
    CHECK(worker.busy);
    CHECK_THROWS(WorkerNotAvailableException, worker.assign());
    worker.release();
    CHECK(!worker.busy);
    CHECK_NEAR(worker.calc_pay(100), 10000.0);
    CHECK_NEAR(worker.calc_pay(170), 17000.0 + 10 * 100 * 0.5);
    worker.hourly_rate = -1;
    CHECK_THROWS(InvalidWorkerDataException, worker.check_rate());
}

TEST(People_WorkerQualification) {
    Worker worker = make_worker();
    Qualification qualification;
    qualification.name = "Crane";
    qualification.issued_year = 2020;
    qualification.valid_years = 3;
    worker.qualifications.push_back(qualification);
    CHECK(worker.has_qualification("Crane", 2021));
    CHECK(!worker.has_qualification("Crane", 2030));
    CHECK(!worker.has_qualification("Welding", 2021));
}

TEST(People_Foreman) {
    Foreman foreman = make_person<Foreman>("Ola");
    Worker first = make_worker("A");
    Worker second = make_worker("B");
    foreman.add_worker(first);
    foreman.add_worker(second);
    CHECK_EQ(foreman.team.size(), static_cast<std::size_t>(2));
    CHECK_THROWS(WorkerNotAvailableException, foreman.add_worker(first));
    CHECK_NEAR(foreman.team_payroll(10), 2 * 10 * 100 * 1.1);
    foreman.remove_worker(first);
    CHECK_EQ(foreman.team.size(), static_cast<std::size_t>(1));
    CHECK(!first.busy);
}

TEST(People_HRManager) {
    HRManager manager = make_person<HRManager>("Hanna");
    CHECK_NEAR(manager.average_salary(), 0.0);
    Worker first = make_worker("A");
    Worker second = make_worker("B");
    second.base_salary = 3000.0;
    manager.vacancies = 1;
    manager.hire(first);
    manager.hire(second);
    CHECK_EQ(manager.vacancies, 0);
    CHECK_NEAR(manager.average_salary(), 2000.0);
    manager.fire(first);
    CHECK(!first.active);
    CHECK_EQ(manager.vacancies, 1);
    CHECK_EQ(manager.employees.size(), static_cast<std::size_t>(1));
}

TEST(People_Client) {
    Client client = make_person<Client>("Kari");
    client.deposit(100);
    client.pay(40);
    CHECK_NEAR(client.balance, 60.0);
    CHECK_THROWS(InsufficientFundsException, client.pay(1000));
    CHECK(!client.is_vip());
    client.projects_count = 3;
    CHECK(client.is_vip());
}

TEST(People_Subcontractor) {
    Subcontractor subcontractor;
    subcontractor.name = "Electro";
    subcontractor.rate_per_day = 500;
    CHECK_NEAR(subcontractor.cost_for(3), 1500.0);
    subcontractor.book(10);
    CHECK_EQ(subcontractor.free_days(), 20);
    CHECK_THROWS(WorkerNotAvailableException, subcontractor.book(25));
}
