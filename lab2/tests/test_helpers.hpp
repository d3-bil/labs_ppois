#pragma once
#include <string>
#include "construction/company.hpp"
#include "construction/safety.hpp"

namespace helpers {

using namespace construction;

inline Address make_address() {
    Address address;
    address.street = "Storgata 1";
    address.city = "Sandefjord";
    address.postal_code = "3210";
    return address;
}

inline ContactInfo make_contact() {
    ContactInfo contact;
    contact.phone = "+4712345678";
    contact.email = "a@b.no";
    contact.address = make_address();
    return contact;
}

template <typename PersonType>
PersonType make_person(const std::string& first_name) {
    PersonType person;
    person.first_name = first_name;
    person.last_name = "Test";
    person.birth_year = 1990;
    person.contact = make_contact();
    return person;
}

inline Worker make_worker(const std::string& first_name = "Per", double rate = 100.0) {
    Worker worker = make_person<Worker>(first_name);
    worker.hourly_rate = rate;
    worker.base_salary = 1000.0;
    worker.hired_year = 2020;
    return worker;
}

inline Material make_material(const std::string& name = "Cement") {
    Material material;
    material.name = name;
    material.price_per_unit = 10.0;
    material.weight_per_unit = 2.0;
    return material;
}

struct World {
    Foreman foreman = make_person<Foreman>("Ola");
    Client client = make_person<Client>("Kari");
    Site site;
    Project project;

    World() {
        site.foreman = &foreman;
        project.name = "House";
        project.client = &client;
        project.site = &site;
        project.budget = 1000.0;
        project.deadline_day = 100;
        project.permit.valid_days = 365;
    }
    World(const World&) = delete;
    World& operator=(const World&) = delete;
};

}  // namespace helpers
