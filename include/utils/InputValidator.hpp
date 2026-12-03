#ifndef DEVCOLLAB_INPUT_VALIDATOR_HPP
#define DEVCOLLAB_INPUT_VALIDATOR_HPP

#include <string>

namespace devcollab::utils {

class InputValidator {
public:
    static bool isValidUsername(const std::string& username);
    static bool isValidEmail(const std::string& email);
    static bool isStrongPassword(const std::string& password);
    static bool isNonEmpty(const std::string& text);
    static std::string trim(const std::string& text);
    static std::string toLower(const std::string& text);
};

} // namespace devcollab::utils

#endif // DEVCOLLAB_INPUT_VALIDATOR_HPP
