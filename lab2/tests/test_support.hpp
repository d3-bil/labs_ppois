#pragma once

#include <string>

#include "company/ConstructionCompany.hpp"
#include "company/Notification.hpp"
#include "company/Timesheet.hpp"
#include "company/WorkSchedule.hpp"
#include "core/Address.hpp"
#include "core/ContactInfo.hpp"
#include "core/Exceptions.hpp"
#include "core/Person.hpp"
#include "core/StringUtils.hpp"
#include "customer/Client.hpp"
#include "equipment/ConcreteMixer.hpp"
#include "equipment/Crane.hpp"
#include "equipment/Equipment.hpp"
#include "equipment/EquipmentRental.hpp"
#include "equipment/Excavator.hpp"
#include "equipment/MaintenanceRecord.hpp"
#include "finance/BankAccount.hpp"
#include "finance/Budget.hpp"
#include "finance/Contract.hpp"
#include "finance/ExpenseTracker.hpp"
#include "finance/Invoice.hpp"
#include "finance/Payment.hpp"
#include "finance/Salary.hpp"
#include "finance/TaxCalculator.hpp"
#include "materials/Material.hpp"
#include "materials/MaterialDelivery.hpp"
#include "materials/PurchaseOrder.hpp"
#include "materials/StockItem.hpp"
#include "materials/Supplier.hpp"
#include "materials/Warehouse.hpp"
#include "projects/Blueprint.hpp"
#include "projects/Building.hpp"
#include "projects/Estimate.hpp"
#include "projects/Permit.hpp"
#include "projects/Project.hpp"
#include "projects/Site.hpp"
#include "projects/Stage.hpp"
#include "projects/Task.hpp"
#include "safety/IncidentReport.hpp"
#include "safety/Inspection.hpp"
#include "safety/Insurance.hpp"
#include "safety/QualityCheck.hpp"
#include "safety/SafetyTraining.hpp"
#include "safety/Warranty.hpp"
#include "staff/Accountant.hpp"
#include "staff/Architect.hpp"
#include "staff/Employee.hpp"
#include "staff/Engineer.hpp"
#include "staff/Foreman.hpp"
#include "staff/HRManager.hpp"
#include "staff/Qualification.hpp"
#include "staff/SafetyInspector.hpp"
#include "staff/Subcontractor.hpp"
#include "staff/Worker.hpp"

namespace support {

Address make_address();
ContactInfo make_contact();
Worker make_worker(const std::string& first_name = "Per", double rate = 100.0);
Material make_material(const std::string& name = "Cement");

template <typename PersonType>
PersonType make_person(const std::string& first_name) {
    PersonType person;
    person.first_name = first_name;
    person.last_name = "Test";
    person.birth_year = 1990;
    person.contact = make_contact();
    return person;
}

struct World {
    Foreman foreman = make_person<Foreman>("Ola");
    Client client = make_person<Client>("Kari");
    Site site;
    Project project;

    World();
    World(const World&) = delete;
    World& operator=(const World&) = delete;
};

}  // namespace support
