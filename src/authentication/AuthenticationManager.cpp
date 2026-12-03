#include "authentication/AuthenticationManager.hpp"
#include "authentication/PasswordHasher.hpp"
#include "utils/AppException.hpp"
#include "utils/InputValidator.hpp"

namespace devcollab::authentication {

AuthenticationManager::AuthenticationManager(user::UserManager& userManager)
    : userManager_(userManager), currentUser_(nullptr) {}

std::shared_ptr<user::User> AuthenticationManager::login(const std::string& username, const std::string& password) {
    auto found = userManager_.findByUsername(username);
    if (!found) {
        throw utils::AuthException("Account does not exist: " + username);
    }
    if (!PasswordHasher::verifyPassword(password, found->getPasswordHash())) {
        throw utils::AuthException("Incorrect password for user: " + username);
    }
    currentUser_ = found;
    return currentUser_;
}

void AuthenticationManager::logout() {
    currentUser_ = nullptr;
}

void AuthenticationManager::changePassword(const std::string& oldPassword, const std::string& newPassword) {
    if (!currentUser_) {
        throw utils::AuthException("No active session. Please login first.");
    }
    if (!PasswordHasher::verifyPassword(oldPassword, currentUser_->getPasswordHash())) {
        throw utils::AuthException("Current password verification failed.");
    }
    if (!utils::InputValidator::isStrongPassword(newPassword)) {
        throw utils::ValidationException("New password must be at least 6 characters with letters and digits.");
    }
    currentUser_->setPasswordHash(PasswordHasher::hashPassword(newPassword));
    userManager_.save();
}

} // namespace devcollab::authentication
