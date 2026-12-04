// Единая точка входа: все тесты собираются в один бинарник и запускаются из консоли (make test).
#include "test_cli.hpp"
#include "test_finance_safety_company.hpp"
#include "test_materials_equipment.hpp"
#include "test_people.hpp"
#include "test_projects.hpp"

int main() { return testing::run_all(); }
