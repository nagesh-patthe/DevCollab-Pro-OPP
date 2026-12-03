#include "utils/InputValidator.hpp"

#include <algorithm>
#include <cctype>

namespace devcollab::utils {

std::string InputValidator::trim(const std::string& text) {
    size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

std::string InputValidator::toLower(const std::string& text) {
    std::string out = text;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char c) {
        return static_cast<char>(std::tolower(c));
    });
    return out;
}

bool InputValidator::isNonEmpty(const std::string& text) {
    return !trim(text).empty();
}

bool InputValidator::isValidUsername(const std::string& username) {
    std::string clean = trim(username);
    if (clean.size() < 3 || clean.size() > 32) return false;
    for (unsigned char ch : clean) {
        if (!std::isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool InputValidator::isValidEmail(const std::string& email) {
    std::string clean = trim(email);
    size_t atPos = clean.find('@');
    if (atPos == std::string::npos || atPos == 0) return false;
    size_t dotPos = clean.find('.', atPos + 1);
    if (dotPos == std::string::npos || dotPos <= atPos + 1 || dotPos + 1 >= clean.size()) {
        return false;
    }
    return clean.find(' ') == std::string::npos;
}

bool InputValidator::isStrongPassword(const std::string& password) {
    if (password.size() < 6) return false;
    bool hasLetter = false;
    bool hasDigit = false;
    for (unsigned char ch : password) {
        if (std::isalpha(ch)) hasLetter = true;
        if (std::isdigit(ch)) hasDigit = true;
    }
    return hasLetter && hasDigit;
}

} // namespace devcollab::utils
