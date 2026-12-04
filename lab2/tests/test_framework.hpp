#pragma once
// Минимальный фреймворк unit-тестов: регистрация тестов, проверки, запуск из консоли.
#include <cmath>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace testing {

struct AssertionFailure {
    std::string message;
};

struct TestCase {
    std::string name;
    std::function<void()> body;
};

inline std::vector<TestCase>& registry() {
    static std::vector<TestCase> tests;
    return tests;
}

struct Registrar {
    Registrar(const std::string& name, std::function<void()> body) { registry().push_back({name, body}); }
};

inline void fail(const std::string& message, const char* file, int line) {
    std::ostringstream text;
    text << file << ":" << line << ": " << message;
    throw AssertionFailure{text.str()};
}

template <typename Left, typename Right>
void check_equal(const Left& left, const Right& right, const char* expression, const char* file, int line) {
    if (!(left == right)) {
        std::ostringstream text;
        text << expression << " (получено: " << left << ", ожидалось: " << right << ")";
        fail(text.str(), file, line);
    }
}

inline int run_all() {
    int failed = 0;
    for (const TestCase& test : registry()) {
        try {
            test.body();
        } catch (const AssertionFailure& failure) {
            std::cout << "[FAIL] " << test.name << "\n    " << failure.message << "\n";
            ++failed;
        } catch (const std::exception& error) {
            std::cout << "[FAIL] " << test.name << "\n    неожиданное исключение: " << error.what() << "\n";
            ++failed;
        }
    }
    std::cout << registry().size() - failed << " из " << registry().size() << " тестов прошли\n";
    return failed == 0 ? 0 : 1;
}

}  // namespace testing

#define TEST(name)                                           \
    static void name();                                      \
    static testing::Registrar registrar_##name(#name, name); \
    static void name()

#define CHECK(condition) \
    do { if (!(condition)) testing::fail("CHECK(" #condition ")", __FILE__, __LINE__); } while (false)

#define CHECK_EQ(left, right) testing::check_equal((left), (right), #left " == " #right, __FILE__, __LINE__)

#define CHECK_NEAR(left, right) \
    do { if (std::fabs((left) - (right)) > 1e-6) testing::fail("CHECK_NEAR(" #left ", " #right ")", __FILE__, __LINE__); } while (false)

#define CHECK_THROWS(exception_type, expression)                                               \
    do {                                                                                       \
        bool thrown = false;                                                                   \
        try { expression; } catch (const exception_type&) { thrown = true; }                  \
        if (!thrown) testing::fail("ожидалось " #exception_type " в " #expression, __FILE__, __LINE__); \
    } while (false)
