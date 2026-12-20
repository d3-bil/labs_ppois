#include "test_support.hpp"

namespace support {

Address make_address() {
    Address address;
    address.street = "Storgata 1";
    address.city = "Sandefjord";
    address.postal_code = "3210";
    return address;
}

ContactInfo make_contact() {
    ContactInfo contact;
    contact.phone = "+4712345678";
    contact.email = "a@b.no";
    contact.address = make_address();
    return contact;
}

Worker make_worker(const std::string& first_name, double rate) {
    Worker worker = make_person<Worker>(first_name);
    worker.hourly_rate = rate;
    worker.base_salary = 1000.0;
    worker.hired_year = 2020;
    return worker;
}

Material make_material(const std::string& name) {
    Material material;
    material.name = name;
    material.price_per_unit = 10.0;
    material.weight_per_unit = 2.0;
    return material;
}

World::World() {
    site.foreman = &foreman;
    project.name = "House";
    project.client = &client;
    project.site = &site;
    project.budget = 1000.0;
    project.deadline_day = 100;
    project.permit.valid_days = 365;
}

}  // namespace support
