#pragma once
#include <string>
#include <cctype>

inline bool isStrongPassword(const std::string& s) {
    if (s.size() < 5) return false;
    bool hasLower=false, hasUpper=false, hasDigit=false, hasAlpha=false;
    for (unsigned char ch : s) {
        if (std::islower(ch)) { hasLower=true; hasAlpha=true; }
        else if (std::isupper(ch)) { hasUpper=true; hasAlpha=true; }
        else if (std::isdigit(ch)) { hasDigit=true; }
    }
    return hasLower && hasUpper && hasDigit && hasAlpha;
}
