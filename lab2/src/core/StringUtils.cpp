#include "core/StringUtils.hpp"

#include <algorithm>
#include <cctype>

std::string to_lower(std::string text) {
    auto lower = [](unsigned char symbol) { return static_cast<char>(std::tolower(symbol)); };
    std::transform(text.begin(), text.end(), text.begin(), lower);
    return text;
}
