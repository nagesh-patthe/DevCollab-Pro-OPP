#ifndef DEVCOLLAB_USER_MANAGER_HPP
#define DEVCOLLAB_USER_MANAGER_HPP

#include "user/User.hpp"
#include "utils/Repository.hpp"

#include <memory>
#include <string>
#include <vector>

namespace devcollab::user {

class UserManager {
private:
    utils::Repository<User> repo_;

public:
    explicit UserManager(const std::string& storagePath = "data/users.dat");

    void load();
    void save() const;

    std::shared_ptr<Student> registerStudent(const std::string& username, const std::string& fullName,
                                             const std::string& email, const std::string& password,
                                             const std::string& institution = "VIT Pune", int semester = 3);

    std::shared_ptr<Developer> registerDeveloper(const std::string& username, const std::string& fullName,
                                                 const std::string& email, const std::string& password,
                                                 const std::string& primaryLang = "C++17",
                                                 const std::string& specialization = "Backend & OOP");

    std::shared_ptr<Admin> registerAdmin(const std::string& username, const std::string& fullName,
                                         const std::string& email, const std::string& password,
                                         const std::string& department = "Computer Engineering");

    std::shared_ptr<User> findByUsername(const std::string& username) const;
    std::shared_ptr<User> findById(int userId) const;
    bool exists(const std::string& username) const;

    void updateProfile(const std::string& username, const std::string& newFullName, const std::string& newEmail);
    void updateSkill(const std::string& username, const std::string& skillName, int proficiency);
    bool deleteUser(const std::string& username);

    const std::vector<std::shared_ptr<User>>& getAllUsers() const;
    size_t getUserCount() const;
    size_t getDeveloperOrStudentCount() const;
};

} // namespace devcollab::user

#endif // DEVCOLLAB_USER_MANAGER_HPP
