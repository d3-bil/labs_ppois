#pragma once
#include "test_framework.hpp"
#include "test_helpers.hpp"

using namespace helpers;

TEST(Projects_Blueprint) {
    Blueprint blueprint;
    blueprint.area = 100;
    blueprint.floors = 2;
    CHECK_NEAR(blueprint.volume(), 600.0);
    CHECK_NEAR(blueprint.volume(4.0), 800.0);
    blueprint.approve();
    CHECK(blueprint.approved);
    blueprint.revise();
    CHECK(!blueprint.approved);
    CHECK_EQ(blueprint.version, 2);
}

TEST(Projects_Architect) {
    Architect architect = make_person<Architect>("Arne");
    Blueprint created = architect.create_blueprint("House", 100, 2);
    CHECK_EQ(created.title, std::string("House"));
    CHECK_EQ(architect.count_approved(), 0);
    architect.blueprints.front().approve();
    CHECK_EQ(architect.count_approved(), 1);
    architect.revise_blueprint(architect.blueprints.front());
    CHECK_EQ(architect.blueprints.front().version, 2);
    CHECK_THROWS(InvalidProjectDataException, architect.create_blueprint("Bad", 0, 1));
    CHECK_THROWS(InvalidProjectDataException, architect.create_blueprint("Bad", 10, 0));
}

TEST(Projects_Engineer) {
    Engineer engineer = make_person<Engineer>("Eva");
    engineer.max_floors = 5;
    Blueprint blueprint;
    blueprint.area = 10;
    blueprint.floors = 2;
    CHECK(engineer.approve_blueprint(blueprint));
    CHECK(blueprint.approved);
    CHECK_NEAR(engineer.calc_load(blueprint), 60 * 2.4);
    CHECK_NEAR(engineer.estimate_concrete(blueprint), 60 * 0.3);
    blueprint.floors = 50;
    CHECK(!engineer.approve_blueprint(blueprint));
}

TEST(Projects_Permit) {
    Permit permit;
    permit.valid_days = 10;
    CHECK(permit.is_valid(5));
    CHECK(!permit.is_valid(11));
    permit.extend(10);
    CHECK(permit.is_valid(11));
    permit.revoke();
    CHECK(!permit.is_valid(5));
}

TEST(Projects_Task) {
    Task task;
    task.duration_days = 4;
    CHECK_THROWS(WorkerNotAvailableException, task.advance(1));
    Worker worker = make_worker();
    task.assign_worker(worker);
    task.advance(2);
    CHECK_NEAR(task.progress, 0.5);
    CHECK(!task.done);
    task.advance(10);
    CHECK(task.done);
    task.progress = 0.0;
    task.done = false;
    task.finish();
    CHECK(task.done);
    CHECK(!worker.busy);
}

TEST(Projects_Stage) {
    Stage stage;
    CHECK_NEAR(stage.progress(), 0.0);
    CHECK(!stage.is_done());
    Task task;
    task.progress = 0.5;
    stage.add_task(task);
    CHECK_NEAR(stage.progress(), 0.5);
    CHECK(!stage.is_done());
    stage.tasks.front().done = true;
    CHECK(stage.is_done());
}

TEST(Projects_Site) {
    World world;
    Equipment drill;
    CHECK(!world.site.is_staffed());
    Worker worker = make_worker();
    world.foreman.add_worker(worker);
    CHECK(world.site.is_staffed());
    world.site.add_equipment(drill);
    CHECK_EQ(world.site.equipment.size(), static_cast<std::size_t>(1));
    CHECK_THROWS(EquipmentNotAvailableException, world.site.add_equipment(drill));
    world.site.remove_equipment(drill);
    CHECK(drill.available);
    world.site.foreman = nullptr;
    CHECK(!world.site.is_staffed());
}

TEST(Projects_Estimate) {
    Estimate estimate;
    estimate.labor_cost = 100;
    estimate.add_item(make_material(), 5);
    estimate.add_item(make_material(), 5);
    CHECK_NEAR(estimate.total(), 200.0);
    CHECK_NEAR(estimate.with_contingency(), 220.0);
}

TEST(Projects_Building) {
    Building building;
    CHECK_NEAR(building.total_progress(), 0.0);
    CHECK(!building.is_finished());
    Stage late;
    late.order = 2;
    Stage early;
    early.order = 1;
    Task task;
    task.progress = 1.0;
    task.done = true;
    early.add_task(task);
    late.add_task(task);
    building.add_stage(late);
    building.add_stage(early);
    CHECK_EQ(building.stages.front().order, 1);
    CHECK_NEAR(building.total_progress(), 1.0);
    CHECK(building.is_finished());
}

TEST(Projects_Project) {
    World world;
    CHECK(!world.project.is_finished());
    world.project.start(10);
    CHECK_EQ(world.client.projects_count, 1);
    CHECK_EQ(*world.project.started_day, 10);
    world.project.spend(400);
    CHECK_NEAR(world.project.spent, 400.0);
    CHECK_THROWS(BudgetExceededException, world.project.spend(700));
    CHECK_THROWS(InvalidPermitException, world.project.start(1000));
}

TEST(Projects_ProjectBuildingsAndDeadline) {
    World world;
    Building building;
    world.project.add_building(building);
    world.project.check_deadline(50);
    CHECK_THROWS(DeadlineMissedException, world.project.check_deadline(500));
    Stage stage;
    Task task;
    task.done = true;
    stage.add_task(task);
    building.add_stage(stage);
    CHECK(world.project.is_finished());
    world.project.check_deadline(500);
}
