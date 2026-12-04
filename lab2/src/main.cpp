#include <iostream>
#include "cli/company_app.hpp"

int main() {
    construction::cli::CompanyApp app(std::cin, std::cout);
    app.run();
    return 0;
}
