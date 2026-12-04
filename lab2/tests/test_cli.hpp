#pragma once
#include <sstream>
#include "cli/company_app.hpp"
#include "test_framework.hpp"

namespace {

std::string run_app(const std::string& script) {
    std::istringstream input(script);
    std::ostringstream output;
    construction::cli::CompanyApp app(input, output);
    app.run();
    return output.str();
}

bool contains(const std::string& text, const std::string& part) { return text.find(part) != std::string::npos; }

}  // namespace

TEST(Cli_HireAndAssignWorker) {
    std::string out = run_app("1\nPer\nHansen\nMason\n300\n2\n1\n2\n1\n2\n5\n0\n");
    CHECK(contains(out, "Нанят: Per Hansen"));
    CHECK(contains(out, "в бригаде прораба"));
    CHECK(contains(out, "Ошибка: Per Hansen недоступен"));
    CHECK(contains(out, "Нет рабочего с таким номером"));
}

TEST(Cli_ProjectLifecycle) {
    std::string out = run_app("3\nHouse\nKari\n1000\n500\n4\nHouse\n10\n5\nHouse\n100\n5\nHouse\n900\n9\n0\n");
    CHECK(contains(out, "Проект создан: House"));
    CHECK(contains(out, "Проект House начат"));
    CHECK(contains(out, "Потрачено 100 из 500"));
    CHECK(contains(out, "Ошибка: Бюджет House превышен"));
    CHECK(contains(out, "Проект House: 100 / 500"));
}

TEST(Cli_Payment) {
    std::string out = run_app("3\nHouse\nKari\n1000\n500\n8\nHouse\n500\n8\nHouse\n100\n8\nNone\n100\n9\n0\n");
    CHECK(contains(out, "INV-1 оплачен полностью"));
    CHECK(contains(out, "INV-2 оплачен частично"));
    CHECK(contains(out, "Проект None не найден"));
}

TEST(Cli_Materials) {
    std::string out = run_app("6\nCement\n10\n50\n7\nCement\n20\n7\nSand\n1\n7\nCement\n100\n9\n0\n");
    CHECK(contains(out, "Принято на склад: Cement x 50"));
    CHECK(contains(out, "Выдано со склада: Cement x 20"));
    CHECK(contains(out, "Склад: Cement = 30"));
    CHECK(contains(out, "Sand нет на складе"));
    CHECK(contains(out, "Не хватает Cement"));
}

TEST(Cli_InputErrors) {
    std::string out = run_app("abc\n42\n-1\n3\nX\nY\nnot-a-number\n1\nA\nB\nT\n-5\n0\n");
    CHECK(contains(out, "Нужно ввести номер пункта"));
    CHECK(contains(out, "Ожидалось число"));
    CHECK(contains(out, "Ставка не может быть отрицательной"));
    CHECK(contains(out, "Неизвестный пункт меню"));
}

TEST(Cli_EndOfInputAndStartUnknownProject) {
    std::string out = run_app("4\nNothing\n1\n");
    CHECK(contains(out, "Проект Nothing не найден"));
    CHECK(contains(out, "Ожидалось число, получено: "));
}

TEST(Cli_ExecuteExit) {
    std::istringstream input("");
    std::ostringstream output;
    construction::cli::CompanyApp app(input, output);
    CHECK(!app.execute(construction::cli::MenuChoice::Exit));
    CHECK(app.execute(construction::cli::MenuChoice::Report));
}
