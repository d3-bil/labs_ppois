#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "test_support.hpp"

using namespace support;

TEST_CASE("Projects_Blueprint", "[projects]") {
    Blueprint blueprint;
    blueprint.area = 100;
    blueprint.floors = 2;
    CHECK((blueprint.volume()) == Catch::Approx(600.0));
    CHECK((blueprint.volume(4.0)) == Catch::Approx(800.0));
    blueprint.approve();
    CHECK(blueprint.approved);
    blueprint.revise();
    CHECK(!blueprint.approved);
    CHECK((blueprint.version) == (2));
}

TEST_CASE("Projects_Architect", "[projects]") {
    Architect architect = make_person<Architect>("Arne");
    Blueprint created = architect.create_blueprint("House", 100, 2);
    CHECK((created.title) == (std::string("House")));
    CHECK((architect.count_approved()) == (0));
    architect.blueprints.front().approve();
    CHECK((architect.count_approved()) == (1));
    architect.revise_blueprint(architect.blueprints.front());
    CHECK((architect.blueprints.front().version) == (2));
    CHECK_THROWS_AS(architect.create_blueprint("Bad", 0, 1), InvalidProjectDataException);
    CHECK_THROWS_AS(architect.create_blueprint("Bad", 10, 0), InvalidProjectDataException);
}

TEST_CASE("Projects_Engineer", "[projects]") {
    Engineer engineer = make_person<Engineer>("Eva");
    engineer.max_floors = 5;
    Blueprint blueprint;
    blueprint.area = 10;
    blueprint.floors = 2;
    CHECK(engineer.approve_blueprint(blueprint));
    CHECK(blueprint.approved);
    CHECK((engineer.calc_load(blueprint)) == Catch::Approx(60 * 2.4));
    CHECK((engineer.estimate_concrete(blueprint)) == Catch::Approx(60 * 0.3));
    blueprint.floors = 50;
    CHECK(!engineer.approve_blueprint(blueprint));
}

TEST_CASE("Projects_Permit", "[projects]") {
    Permit permit;
    permit.valid_days = 10;
    CHECK(permit.is_valid(5));
    CHECK(!permit.is_valid(11));
    permit.extend(10);
    CHECK(permit.is_valid(11));
    permit.revoke();
    CHECK(!permit.is_valid(5));
}

TEST_CASE("Projects_Task", "[projects]") {
    Task task;
    task.duration_days = 4;
    CHECK_THROWS_AS(task.advance(1), WorkerNotAvailableException);
    Worker worker = make_worker();
    task.assign_worker(worker);
    task.advance(2);
    CHECK((task.progress) == Catch::Approx(0.5));
    CHECK(!task.done);
    task.advance(10);
    CHECK(task.done);
    task.progress = 0.0;
    task.done = false;
    task.finish();
    CHECK(task.done);
    CHECK(!worker.busy);
}

TEST_CASE("Projects_Stage", "[projects]") {
    Stage stage;
    CHECK((stage.progress()) == Catch::Approx(0.0));
    CHECK(!stage.is_done());
    Task task;
    task.progress = 0.5;
    stage.add_task(task);
    CHECK((stage.progress()) == Catch::Approx(0.5));
    CHECK(!stage.is_done());
    stage.tasks.front().done = true;
    CHECK(stage.is_done());
}

TEST_CASE("Projects_Site", "[projects]") {
    World world;
    Equipment drill;
    CHECK(!world.site.is_staffed());
    Worker worker = make_worker();
    world.foreman.add_worker(worker);
    CHECK(world.site.is_staffed());
    world.site.add_equipment(drill);
    CHECK((world.site.equipment.size()) == (static_cast<std::size_t>(1)));
    CHECK_THROWS_AS(world.site.add_equipment(drill), EquipmentNotAvailableException);
    world.site.remove_equipment(drill);
    CHECK(drill.available);
    world.site.foreman = nullptr;
    CHECK(!world.site.is_staffed());
}

TEST_CASE("Projects_Estimate", "[projects]") {
    Estimate estimate;
    estimate.labor_cost = 100;
    estimate.add_item(make_material(), 5);
    estimate.add_item(make_material(), 5);
    CHECK((estimate.total()) == Catch::Approx(200.0));
    CHECK((estimate.with_contingency()) == Catch::Approx(220.0));
}

TEST_CASE("Projects_Building", "[projects]") {
    Building building;
    CHECK((building.total_progress()) == Catch::Approx(0.0));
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
    CHECK((building.stages.front().order) == (1));
    CHECK((building.total_progress()) == Catch::Approx(1.0));
    CHECK(building.is_finished());
}

TEST_CASE("Projects_Project", "[projects]") {
    World world;
    CHECK(!world.project.is_finished());
    world.project.start(10);
    CHECK((world.client.projects_count) == (1));
    CHECK((*world.project.started_day) == (10));
    world.project.spend(400);
    CHECK((world.project.spent) == Catch::Approx(400.0));
    CHECK_THROWS_AS(world.project.spend(700), BudgetExceededException);
    CHECK_THROWS_AS(world.project.start(1000), InvalidPermitException);
}

TEST_CASE("Projects_ProjectBuildingsAndDeadline", "[projects]") {
    World world;
    Building building;
    world.project.add_building(building);
    world.project.check_deadline(50);
    CHECK_THROWS_AS(world.project.check_deadline(500), DeadlineMissedException);
    Stage stage;
    Task task;
    task.done = true;
    stage.add_task(task);
    building.add_stage(stage);
    CHECK(world.project.is_finished());
    world.project.check_deadline(500);
}
