#pragma once
#include "test_framework.hpp"
#include "test_helpers.hpp"

using namespace helpers;

TEST(Materials_Material) {
    Material material = make_material();
    CHECK_NEAR(material.cost_for(5), 50.0);
    CHECK_NEAR(material.total_weight(5), 10.0);
    material.apply_discount(10);
    CHECK_NEAR(material.price_per_unit, 9.0);
}

TEST(Materials_Supplier) {
    Supplier supplier;
    Material material = make_material();
    CHECK(!supplier.offers(material));
    supplier.add_to_catalog(material);
    CHECK(supplier.offers(material));
    supplier.rate(9.0);
    CHECK_NEAR(supplier.rating, 7.0);
    CHECK_THROWS(InvalidMaterialDataException, supplier.rate(11));
    CHECK_THROWS(InvalidMaterialDataException, supplier.rate(-1));
}

TEST(Materials_StockItem) {
    StockItem item;
    item.material = make_material();
    item.add(20);
    CHECK(!item.is_low());
    item.remove(15);
    CHECK(item.is_low());
    CHECK_THROWS(MaterialShortageException, item.remove(100));
}

TEST(Materials_Warehouse) {
    Warehouse warehouse;
    warehouse.capacity = 100;
    Material material = make_material();
    CHECK(warehouse.find(material) == nullptr);
    warehouse.receive(material, 10);
    warehouse.receive(material, 5);
    CHECK_EQ(warehouse.items.size(), static_cast<std::size_t>(1));
    CHECK_NEAR(warehouse.used_capacity(), 30.0);
    warehouse.issue(material, 5);
    CHECK_NEAR(warehouse.find(material)->quantity, 10.0);
    CHECK_THROWS(InvalidMaterialDataException, warehouse.receive(material, 1000));
    CHECK_THROWS(MaterialShortageException, warehouse.issue(make_material("Sand"), 1));
    CHECK_THROWS(MaterialShortageException, warehouse.issue(material, 1000));
}

TEST(Materials_PurchaseOrder) {
    Supplier supplier;
    PurchaseOrder order;
    order.supplier = &supplier;
    order.material = make_material();
    order.quantity = 4;
    order.validate();
    CHECK_NEAR(order.total_price(), 40.0);
    CHECK(!order.is_valid());
    supplier.add_to_catalog(order.material);
    CHECK(order.is_valid());
    order.mark_delivered();
    CHECK(order.delivered);
    order.quantity = 0;
    CHECK_THROWS(InvalidMaterialDataException, order.validate());
    order.supplier = nullptr;
    CHECK(!order.is_valid());
}

TEST(Materials_Delivery) {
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

TEST(Equipment_Basic) {
    Equipment equipment;
    equipment.name = "Drill";
    equipment.reserve();
    CHECK(!equipment.available);
    CHECK_THROWS(EquipmentNotAvailableException, equipment.reserve());
    equipment.return_back();
    CHECK(equipment.available);
    equipment.wear(2000);
    CHECK(!equipment.available);
}

TEST(Equipment_Crane) {
    Crane crane;
    crane.max_load = 10;
    CHECK(crane.can_lift(5));
    CHECK(!crane.can_lift(50));
    crane.lift(5);
    CHECK_NEAR(crane.hours_used, 0.5);
    CHECK_THROWS(SafetyViolationException, crane.lift(50));
}

TEST(Equipment_ExcavatorAndMixer) {
    Excavator excavator;
    excavator.bucket_volume = 2;
    excavator.fuel_per_hour = 5;
    CHECK_NEAR(excavator.dig_volume(1), 120.0);
    CHECK_NEAR(excavator.fuel_needed(3), 15.0);
    ConcreteMixer mixer;
    mixer.capacity = 3;
    CHECK_EQ(mixer.batches_needed(10), 4);
    CHECK_NEAR(mixer.mix(), 3.0);
    CHECK_EQ(mixer.batches_done, 1);
}

TEST(Equipment_RentalAndMaintenance) {
    Equipment equipment;
    equipment.daily_cost = 100;
    EquipmentRental rental;
    rental.equipment = &equipment;
    rental.days = 5;
    rental.started_day = 10;
    CHECK_NEAR(rental.total_cost(), 500.0);
    CHECK(!rental.is_overdue(15));
    CHECK(rental.is_overdue(16));
    CHECK_NEAR(rental.penalty(12), 0.0);
    CHECK_NEAR(rental.penalty(17), 2 * 100 * 1.2);
    equipment.hours_used = 500;
    equipment.available = false;
    MaintenanceRecord record;
    record.equipment = &equipment;
    record.cost = 300;
    record.perform();
    CHECK(equipment.available);
    CHECK_NEAR(equipment.hours_used, 0.0);
    CHECK(record.is_expensive(100));
    CHECK(!record.is_expensive(1000));
}
