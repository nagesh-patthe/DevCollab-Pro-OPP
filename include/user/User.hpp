#ifndef DEVCOLLAB_USER_HPP
#define DEVCOLLAB_USER_HPP

#include <iostream>
#include <map>
#include <memory>
#include <string>
#include <vector>

namespace devcollab::user {

/**
 * @brief Base User entity demonstrating encapsulation, static tracking, RAII destructor,
 * virtual polymorphism, and friend stream printing.
 */
class User {
private:
    static int nextUserId_;
    static int activeInstances_;

protected:
    int userId_;
    std::string username_;
    std::string fullName_;
    std::string email_;
    std::string passwordHash_;
    std::string createdAt_;
    std::map<std::string, int> skills_; // skill -> level (1..10)

public:
    User(int id, const std::string& username, const std::string& fullName,
         const std::string& email, const std::string& passwordHash, const std::string& createdAt);
    virtual ~User();

    static int generateNextId();
    static void syncNextId(int observedId);
    static int getActiveInstanceCount();

    int getUserId() const { return userId_; }
    const std::string& getUsername() const { return username_; }
    const std::string& getFullName() const { return fullName_; }
    const std::string& getEmail() const { return email_; }
    const std::string& getPasswordHash() const { return passwordHash_; }
    const std::string& getCreatedAt() const { return createdAt_; }
    const std::map<std::string, int>& getSkills() const { return skills_; }

    void setFullName(const std::string& fullName);
    void setEmail(const std::string& email);
    void setPasswordHash(const std::string& hash);
    void setSkill(const std::string& skillName, int proficiency);
    double getAverageSkillLevel() const;

    virtual std::string getRoleName() const = 0;
    virtual std::string getPermissionsSummary() const = 0;
    virtual void displayProfile(std::ostream& os = std::cout) const;
    virtual std::string serialize() const;

    static std::shared_ptr<User> deserialize(const std::string& recordLine);

    friend std::ostream& operator<<(std::ostream& os, const User& u);
};

class Student : public User {
private:
    std::string institution_;
    int semester_;
    std::string academicTrack_;

public:
    Student(int id, const std::string& username, const std::string& fullName,
            const std::string& email, const std::string& passwordHash, const std::string& createdAt,
            const std::string& institution = "VIT Pune", int semester = 3,
            const std::string& academicTrack = "Computer Engineering");

    const std::string& getInstitution() const { return institution_; }
    int getSemester() const { return semester_; }
    const std::string& getAcademicTrack() const { return academicTrack_; }

    void setInstitution(const std::string& inst) { institution_ = inst; }
    void setSemester(int sem) { semester_ = sem; }
    void setAcademicTrack(const std::string& track) { academicTrack_ = track; }

    std::string getRoleName() const override { return "STUDENT"; }
    std::string getPermissionsSummary() const override;
    void displayProfile(std::ostream& os = std::cout) const override;
    std::string serialize() const override;
};

class Developer : public User {
private:
    std::string primaryLanguage_;
    std::string specialization_;
    int yearsExperience_;

public:
    Developer(int id, const std::string& username, const std::string& fullName,
              const std::string& email, const std::string& passwordHash, const std::string& createdAt,
              const std::string& primaryLanguage = "C++17",
              const std::string& specialization = "Backend & Systems",
              int yearsExperience = 1);

    const std::string& getPrimaryLanguage() const { return primaryLanguage_; }
    const std::string& getSpecialization() const { return specialization_; }
    int getYearsExperience() const { return yearsExperience_; }

    void setPrimaryLanguage(const std::string& lang) { primaryLanguage_ = lang; }
    void setSpecialization(const std::string& spec) { specialization_ = spec; }
    void setYearsExperience(int yrs) { yearsExperience_ = yrs; }

    std::string getRoleName() const override { return "DEVELOPER"; }
    std::string getPermissionsSummary() const override;
    void displayProfile(std::ostream& os = std::cout) const override;
    std::string serialize() const override;
};

class Admin : public User {
private:
    std::string department_;
    int clearanceLevel_;

public:
    Admin(int id, const std::string& username, const std::string& fullName,
          const std::string& email, const std::string& passwordHash, const std::string& createdAt,
          const std::string& department = "Computer Engineering", int clearanceLevel = 3);

    const std::string& getDepartment() const { return department_; }
    int getClearanceLevel() const { return clearanceLevel_; }

    std::string getRoleName() const override { return "ADMIN"; }
    std::string getPermissionsSummary() const override;
    void displayProfile(std::ostream& os = std::cout) const override;
    std::string serialize() const override;
};

} // namespace devcollab::user

#endif // DEVCOLLAB_USER_HPP
