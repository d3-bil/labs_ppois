#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "test_support.hpp"

using namespace support;

TEST_CASE("People_Address", "[people]") {
    Address address = make_address();
    CHECK((address.full()) == (std::string("Storgata 1, 3210 Sandefjord, Norway")));
    CHECK(address.is_in_city("SANDEFJORD"));
    CHECK(!address.is_in_city("Oslo"));
    Address other = address;
    CHECK(address.same_as(other));
    other.street = "Other";
    CHECK(!address.same_as(other));
}

TEST_CASE("People_ContactInfo", "[people]") {
    ContactInfo contact = make_contact();
    CHECK(contact.is_valid_email());
    contact.email = "broken";
    CHECK(!contact.is_valid_email());
    contact.update_phone("+4799999999");
    CHECK((contact.phone) == (std::string("+4799999999")));
    contact.update_phone("12345678");
    CHECK_THROWS_AS(contact.update_phone("12ab"), InvalidWorkerDataException);
    CHECK_THROWS_AS(contact.update_phone("123"), InvalidWorkerDataException);
    Address new_address = make_address();
    new_address.city = "Oslo";
    contact.move(new_address);
    CHECK((contact.address.city) == (std::string("Oslo")));
}

TEST_CASE("People_Person", "[people]") {
    Person person = make_person<Person>("Anna");
    CHECK((person.full_name()) == (std::string("Anna Test")));
    CHECK((person.age(2020)) == (30));
    CHECK(person.is_adult(2020));
    CHECK(!person.is_adult(2000));
}

TEST_CASE("People_Qualification", "[people]") {
    Qualification qualification;
    qualification.name = "Welding";
    qualification.issued_year = 2020;
    qualification.valid_years = 5;
    CHECK(qualification.is_valid(2022));
    CHECK(!qualification.is_valid(2030));
    CHECK((qualification.expires_in(2022)) == (3));
    CHECK((qualification.expires_in(2030)) == (0));
    qualification.upgrade();
    CHECK((qualification.level) == (2));
}

TEST_CASE("People_Employee", "[people]") {
    Worker employee = make_worker();
    employee.validate();
    CHECK((employee.years_of_service(2025)) == (5));
    employee.raise_salary(10);
    CHECK((employee.base_salary) == Catch::Approx(1100.0));
    CHECK_THROWS_AS(employee.raise_salary(0), InvalidWorkerDataException);
    employee.base_salary = -1;
    CHECK_THROWS_AS(employee.validate(), InvalidWorkerDataException);
    employee.dismiss();
    CHECK(!employee.active);
}

TEST_CASE("People_Worker", "[people]") {
    Worker worker = make_worker();
    worker.check_rate();
    worker.assign();
    CHECK(worker.busy);
    CHECK_THROWS_AS(worker.assign(), WorkerNotAvailableException);
    worker.release();
    CHECK(!worker.busy);
    CHECK((worker.calc_pay(100)) == Catch::Approx(10000.0));
    CHECK((worker.calc_pay(170)) == Catch::Approx(17000.0 + 10 * 100 * 0.5));
    worker.hourly_rate = -1;
    CHECK_THROWS_AS(worker.check_rate(), InvalidWorkerDataException);
}

TEST_CASE("People_WorkerQualification", "[people]") {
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

TEST_CASE("People_Foreman", "[people]") {
    Foreman foreman = make_person<Foreman>("Ola");
    Worker first = make_worker("A");
    Worker second = make_worker("B");
    foreman.add_worker(first);
    foreman.add_worker(second);
    CHECK((foreman.team.size()) == (static_cast<std::size_t>(2)));
    CHECK_THROWS_AS(foreman.add_worker(first), WorkerNotAvailableException);
    CHECK((foreman.team_payroll(10)) == Catch::Approx(2 * 10 * 100 * 1.1));
    foreman.remove_worker(first);
    CHECK((foreman.team.size()) == (static_cast<std::size_t>(1)));
    CHECK(!first.busy);
}

TEST_CASE("People_HRManager", "[people]") {
    HRManager manager = make_person<HRManager>("Hanna");
    CHECK((manager.average_salary()) == Catch::Approx(0.0));
    Worker first = make_worker("A");
    Worker second = make_worker("B");
    second.base_salary = 3000.0;
    manager.vacancies = 1;
    manager.hire(first);
    manager.hire(second);
    CHECK((manager.vacancies) == (0));
    CHECK((manager.average_salary()) == Catch::Approx(2000.0));
    manager.fire(first);
    CHECK(!first.active);
    CHECK((manager.vacancies) == (1));
    CHECK((manager.employees.size()) == (static_cast<std::size_t>(1)));
}

TEST_CASE("People_Client", "[people]") {
    Client client = make_person<Client>("Kari");
    client.deposit(100);
    client.pay(40);
    CHECK((client.balance) == Catch::Approx(60.0));
    CHECK_THROWS_AS(client.pay(1000), InsufficientFundsException);
    CHECK(!client.is_vip());
    client.projects_count = 3;
    CHECK(client.is_vip());
}

TEST_CASE("People_Subcontractor", "[people]") {
    Subcontractor subcontractor;
    subcontractor.name = "Electro";
    subcontractor.rate_per_day = 500;
    CHECK((subcontractor.cost_for(3)) == Catch::Approx(1500.0));
    subcontractor.book(10);
    CHECK((subcontractor.free_days()) == (20));
    CHECK_THROWS_AS(subcontractor.book(25), WorkerNotAvailableException);
}
