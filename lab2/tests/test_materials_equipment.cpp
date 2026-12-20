#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "test_support.hpp"

using namespace support;

TEST_CASE("Materials_Material", "[materials]") {
    Material material = make_material();
    CHECK((material.cost_for(5)) == Catch::Approx(50.0));
    CHECK((material.total_weight(5)) == Catch::Approx(10.0));
    material.apply_discount(10);
    CHECK((material.price_per_unit) == Catch::Approx(9.0));
}

TEST_CASE("Materials_Supplier", "[materials]") {
    Supplier supplier;
    Material material = make_material();
    CHECK(!supplier.offers(material));
    supplier.add_to_catalog(material);
    CHECK(supplier.offers(material));
    supplier.rate(9.0);
    CHECK((supplier.rating) == Catch::Approx(7.0));
    CHECK_THROWS_AS(supplier.rate(11), InvalidMaterialDataException);
    CHECK_THROWS_AS(supplier.rate(-1), InvalidMaterialDataException);
}

TEST_CASE("Materials_StockItem", "[materials]") {
    StockItem item;
    item.material = make_material();
    item.add(20);
    CHECK(!item.is_low());
    item.remove(15);
    CHECK(item.is_low());
    CHECK_THROWS_AS(item.remove(100), MaterialShortageException);
}

TEST_CASE("Materials_Warehouse", "[materials]") {
    Warehouse warehouse;
    warehouse.capacity = 100;
    Material material = make_material();
    CHECK(warehouse.find(material) == nullptr);
    warehouse.receive(material, 10);
    warehouse.receive(material, 5);
    CHECK((warehouse.items.size()) == (static_cast<std::size_t>(1)));
    CHECK((warehouse.used_capacity()) == Catch::Approx(30.0));
    warehouse.issue(material, 5);
    CHECK((warehouse.find(material)->quantity) == Catch::Approx(10.0));
    CHECK_THROWS_AS(warehouse.receive(material, 1000), InvalidMaterialDataException);
    CHECK_THROWS_AS(warehouse.issue(make_material("Sand"), 1), MaterialShortageException);
    CHECK_THROWS_AS(warehouse.issue(material, 1000), MaterialShortageException);
}

TEST_CASE("Materials_PurchaseOrder", "[materials]") {
    Supplier supplier;
    PurchaseOrder order;
    order.supplier = &supplier;
    order.material = make_material();
    order.quantity = 4;
    order.validate();
    CHECK((order.total_price()) == Catch::Approx(40.0));
    CHECK(!order.is_valid());
    supplier.add_to_catalog(order.material);
    CHECK(order.is_valid());
    order.mark_delivered();
    CHECK(order.delivered);
    order.quantity = 0;
    CHECK_THROWS_AS(order.validate(), InvalidMaterialDataException);
    order.supplier = nullptr;
    CHECK(!order.is_valid());
}

TEST_CASE("Materials_Delivery", "[materials]") {
    Warehouse warehouse;
    warehouse.capacity = 1000;
    PurchaseOrder order;
    order.material = make_material();
    order.quantity = 10;
    MaterialDelivery delivery;
    delivery.order = &order;
    delivery.warehouse = &warehouse;
    delivery.delivered_qty = 5;
    delivery.unload();
    CHECK(!order.delivered);
    CHECK(!delivery.is_complete());
    delivery.delivered_qty = 10;
    delivery.unload();
    CHECK(order.delivered);
}

TEST_CASE("Equipment_Basic", "[equipment]") {
    Equipment equipment;
    equipment.name = "Drill";
    equipment.reserve();
    CHECK(!equipment.available);
    CHECK_THROWS_AS(equipment.reserve(), EquipmentNotAvailableException);
    equipment.return_back();
    CHECK(equipment.available);
    equipment.wear(2000);
    CHECK(!equipment.available);
}

TEST_CASE("Equipment_Crane", "[equipment]") {
    Crane crane;
    crane.max_load = 10;
    CHECK(crane.can_lift(5));
    CHECK(!crane.can_lift(50));
    crane.lift(5);
    CHECK((crane.hours_used) == Catch::Approx(0.5));
    CHECK_THROWS_AS(crane.lift(50), SafetyViolationException);
}

TEST_CASE("Equipment_ExcavatorAndMixer", "[equipment]") {
    Excavator excavator;
    excavator.bucket_volume = 2;
    excavator.fuel_per_hour = 5;
    CHECK((excavator.dig_volume(1)) == Catch::Approx(120.0));
    CHECK((excavator.fuel_needed(3)) == Catch::Approx(15.0));
    ConcreteMixer mixer;
    mixer.capacity = 3;
    CHECK((mixer.batches_needed(10)) == (4));
    CHECK((mixer.mix()) == Catch::Approx(3.0));
    CHECK((mixer.batches_done) == (1));
}

TEST_CASE("Equipment_RentalAndMaintenance", "[equipment]") {
    Equipment equipment;
    equipment.daily_cost = 100;
    EquipmentRental rental;
    rental.equipment = &equipment;
    rental.days = 5;
    rental.started_day = 10;
    CHECK((rental.total_cost()) == Catch::Approx(500.0));
    CHECK(!rental.is_overdue(15));
    CHECK(rental.is_overdue(16));
    CHECK((rental.penalty(12)) == Catch::Approx(0.0));
    CHECK((rental.penalty(17)) == Catch::Approx(2 * 100 * 1.2));
    equipment.hours_used = 500;
    equipment.available = false;
    MaintenanceRecord record;
    record.equipment = &equipment;
    record.cost = 300;
    record.perform();
    CHECK(equipment.available);
    CHECK((equipment.hours_used) == Catch::Approx(0.0));
    CHECK(record.is_expensive(100));
    CHECK(!record.is_expensive(1000));
}
