#include "user/UserManager.hpp"
#include "authentication/PasswordHasher.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/InputValidator.hpp"

namespace devcollab::user {

namespace {
void validateRegistrationInputs(const UserManager& mgr, const std::string& username,
                                const std::string& fullName, const std::string& email,
                                const std::string& password) {
    if (!utils::InputValidator::isValidUsername(username)) {
        throw utils::ValidationException("Username must be 3-32 alphanumeric/underscore/hyphen characters.");
    }
    if (mgr.exists(username)) {
        throw utils::ValidationException("Username already exists: " + username);
    }
    if (!utils::InputValidator::isNonEmpty(fullName)) {
        throw utils::ValidationException("Full name cannot be empty.");
    }
    if (!utils::InputValidator::isValidEmail(email)) {
        throw utils::ValidationException("Invalid email format: " + email);
    }
    if (!utils::InputValidator::isStrongPassword(password)) {
        throw utils::ValidationException("Password must be at least 6 characters and contain letters and digits.");
    }
}
} // namespace

UserManager::UserManager(const std::string& storagePath) : repo_(storagePath) {
    load();
}

void UserManager::load() {
    repo_.loadFromFile([](const std::string& line) {
        return User::deserialize(line);
    });
}

void UserManager::save() const {
    repo_.saveToFile([](const User& u) {
        return u.serialize();
    });
}

std::shared_ptr<Student> UserManager::registerStudent(const std::string& username, const std::string& fullName,
                                                      const std::string& email, const std::string& password,
                                                      const std::string& institution, int semester) {
    std::string uname = utils::InputValidator::trim(username);
    validateRegistrationInputs(*this, uname, fullName, email, password);

    auto obj = std::make_shared<Student>(
        User::generateNextId(),
        uname,
        utils::InputValidator::trim(fullName),
        utils::InputValidator::trim(email),
        authentication::PasswordHasher::hashPassword(password),
        utils::FileSystemHelper::getCurrentTimestamp(),
        institution,
        semester
    );
    repo_.add(obj);
    save();
    return obj;
}

std::shared_ptr<Developer> UserManager::registerDeveloper(const std::string& username, const std::string& fullName,
                                                          const std::string& email, const std::string& password,
                                                          const std::string& primaryLang,
                                                          const std::string& specialization) {
    std::string uname = utils::InputValidator::trim(username);
    validateRegistrationInputs(*this, uname, fullName, email, password);

    auto obj = std::make_shared<Developer>(
        User::generateNextId(),
        uname,
        utils::InputValidator::trim(fullName),
        utils::InputValidator::trim(email),
        authentication::PasswordHasher::hashPassword(password),
        utils::FileSystemHelper::getCurrentTimestamp(),
        primaryLang,
        specialization
    );
    repo_.add(obj);
    save();
    return obj;
}

std::shared_ptr<Admin> UserManager::registerAdmin(const std::string& username, const std::string& fullName,
                                                  const std::string& email, const std::string& password,
                                                  const std::string& department) {
    std::string uname = utils::InputValidator::trim(username);
    validateRegistrationInputs(*this, uname, fullName, email, password);

    auto obj = std::make_shared<Admin>(
        User::generateNextId(),
        uname,
        utils::InputValidator::trim(fullName),
        utils::InputValidator::trim(email),
        authentication::PasswordHasher::hashPassword(password),
        utils::FileSystemHelper::getCurrentTimestamp(),
        department
    );
    repo_.add(obj);
    save();
    return obj;
}

std::shared_ptr<User> UserManager::findByUsername(const std::string& username) const {
    std::string clean = utils::InputValidator::trim(username);
    return repo_.findFirst([&](const User& u) { return u.getUsername() == clean; });
}

std::shared_ptr<User> UserManager::findById(int userId) const {
    return repo_.findFirst([&](const User& u) { return u.getUserId() == userId; });
}

bool UserManager::exists(const std::string& username) const {
    return findByUsername(username) != nullptr;
}

void UserManager::updateProfile(const std::string& username, const std::string& newFullName, const std::string& newEmail) {
    auto u = findByUsername(username);
    if (!u) {
        throw utils::ValidationException("User not found: " + username);
    }
    if (!newFullName.empty()) u->setFullName(newFullName);
    if (!newEmail.empty()) u->setEmail(newEmail);
    save();
}

void UserManager::updateSkill(const std::string& username, const std::string& skillName, int proficiency) {
    auto u = findByUsername(username);
    if (!u) {
        throw utils::ValidationException("User not found: " + username);
    }
    u->setSkill(skillName, proficiency);
    save();
}

bool UserManager::deleteUser(const std::string& username) {
    std::string clean = utils::InputValidator::trim(username);
    bool removed = repo_.removeWhere([&](const User& u) { return u.getUsername() == clean; });
    if (removed) save();
    return removed;
}

const std::vector<std::shared_ptr<User>>& UserManager::getAllUsers() const {
    return repo_.getAll();
}

size_t UserManager::getUserCount() const {
    return repo_.count();
}

size_t UserManager::getDeveloperOrStudentCount() const {
    size_t cnt = 0;
    for (const auto& u : repo_.getAll()) {
        if (u && (u->getRoleName() == "DEVELOPER" || u->getRoleName() == "STUDENT")) {
            ++cnt;
        }
    }
    return cnt;
}

} // namespace devcollab::user
