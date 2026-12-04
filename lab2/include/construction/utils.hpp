#pragma once
#include <algorithm>
#include <cctype>
#include <string>

namespace construction {

inline std::string to_lower(std::string s) {
    std::transform(s.begin(), s.end(), s.begin(),
                   [](unsigned char c) { return std::tolower(c); });
    return s;
}

}  // namespace construction
