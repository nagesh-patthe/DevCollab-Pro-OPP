#ifndef DEVCOLLAB_AUTHENTICATION_MANAGER_HPP
#define DEVCOLLAB_AUTHENTICATION_MANAGER_HPP

#include "user/User.hpp"
#include "user/UserManager.hpp"

#include <memory>
#include <string>

namespace devcollab::authentication {

class AuthenticationManager {
private:
    user::UserManager& userManager_;
    std::shared_ptr<user::User> currentUser_;

public:
    explicit AuthenticationManager(user::UserManager& userManager);

    std::shared_ptr<user::User> login(const std::string& username, const std::string& password);
    void logout();
    void changePassword(const std::string& oldPassword, const std::string& newPassword);

    bool isLoggedIn() const { return currentUser_ != nullptr; }
    std::shared_ptr<user::User> getCurrentUser() const { return currentUser_; }
};

} // namespace devcollab::authentication

#endif // DEVCOLLAB_AUTHENTICATION_MANAGER_HPP
