#include "user/User.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/InputValidator.hpp"
#include "utils/StorageUtils.hpp"

#include <sstream>

namespace devcollab::user {

int User::nextUserId_ = 1001;
int User::activeInstances_ = 0;

User::User(int id, const std::string& username, const std::string& fullName,
           const std::string& email, const std::string& passwordHash, const std::string& createdAt)
    : userId_(id), username_(username), fullName_(fullName), email_(email),
      passwordHash_(passwordHash), createdAt_(createdAt) {
    syncNextId(id);
    ++activeInstances_;
}

User::~User() {
    --activeInstances_;
}

int User::generateNextId() {
    return nextUserId_++;
}

void User::syncNextId(int observedId) {
    if (observedId >= nextUserId_) {
        nextUserId_ = observedId + 1;
    }
}

int User::getActiveInstanceCount() {
    return activeInstances_;
}

void User::setFullName(const std::string& fullName) {
    if (!utils::InputValidator::isNonEmpty(fullName)) {
        throw utils::ValidationException("Full name cannot be empty.");
    }
    fullName_ = utils::InputValidator::trim(fullName);
}

void User::setEmail(const std::string& email) {
    if (!utils::InputValidator::isValidEmail(email)) {
        throw utils::ValidationException("Invalid email address: " + email);
    }
    email_ = utils::InputValidator::trim(email);
}

void User::setPasswordHash(const std::string& hash) {
    passwordHash_ = hash;
}

void User::setSkill(const std::string& skillName, int proficiency) {
    std::string clean = utils::InputValidator::trim(skillName);
    if (clean.empty()) {
        throw utils::ValidationException("Skill name cannot be empty.");
    }
    skills_[clean] = utils::clampValue(proficiency, 1, 10);
}

double User::getAverageSkillLevel() const {
    if (skills_.empty()) return 0.0;
    double sum = 0.0;
    for (const auto& kv : skills_) {
        sum += kv.second;
    }
    return sum / static_cast<double>(skills_.size());
}

void User::displayProfile(std::ostream& os) const {
    os << "  ID         : " << userId_ << " (" << getRoleName() << ")\n"
       << "  Username   : " << username_ << "\n"
       << "  Full Name  : " << fullName_ << "\n"
       << "  Email      : " << email_ << "\n"
       << "  Created At : " << createdAt_ << "\n"
       << "  Privileges : " << getPermissionsSummary() << "\n"
       << "  Skills     : ";
    if (skills_.empty()) {
        os << "None recorded";
    } else {
        bool first = true;
        for (const auto& kv : skills_) {
            if (!first) os << ", ";
            os << kv.first << " (" << kv.second << "/10)";
            first = false;
        }
    }
    os << "\n";
}

namespace {
std::string serializeSkills(const std::map<std::string, int>& skills) {
    std::ostringstream ss;
    bool first = true;
    for (const auto& kv : skills) {
        if (!first) ss << ";";
        ss << kv.first << "=" << kv.second;
        first = false;
    }
    return ss.str();
}

void deserializeSkills(const std::string& raw, User& target) {
    if (raw.empty()) return;
    std::istringstream ss(raw);
    std::string item;
    while (std::getline(ss, item, ';')) {
        size_t eq = item.find('=');
        if (eq != std::string::npos) {
            std::string k = item.substr(0, eq);
            int v = std::stoi(item.substr(eq + 1));
            target.setSkill(k, v);
        }
    }
}
} // namespace

std::string User::serialize() const {
    using utils::FileSystemHelper;
    std::ostringstream ss;
    ss << getRoleName() << "|" << userId_ << "|"
       << FileSystemHelper::encodeField(username_) << "|"
       << FileSystemHelper::encodeField(fullName_) << "|"
       << FileSystemHelper::encodeField(email_) << "|"
       << FileSystemHelper::encodeField(passwordHash_) << "|"
       << FileSystemHelper::encodeField(createdAt_) << "|"
       << FileSystemHelper::encodeField(serializeSkills(skills_));
    return ss.str();
}

std::ostream& operator<<(std::ostream& os, const User& u) {
    os << "[" << u.getRoleName() << " #" << u.userId_ << "] " << u.fullName_ << " (@" << u.username_ << ")";
    return os;
}

// --- Student ---
Student::Student(int id, const std::string& username, const std::string& fullName,
                 const std::string& email, const std::string& passwordHash, const std::string& createdAt,
                 const std::string& institution, int semester, const std::string& academicTrack)
    : User(id, username, fullName, email, passwordHash, createdAt),
      institution_(institution), semester_(semester), academicTrack_(academicTrack) {}

std::string Student::getPermissionsSummary() const {
    return "Submit Code, Benchmark Algorithms, View Learning Feedback (SDG 4)";
}

void Student::displayProfile(std::ostream& os) const {
    User::displayProfile(os);
    os << "  Institution: " << institution_ << " (Sem " << semester_ << ", " << academicTrack_ << ")\n";
}

std::string Student::serialize() const {
    using utils::FileSystemHelper;
    return User::serialize() + "|" + FileSystemHelper::encodeField(institution_) + "|" +
           std::to_string(semester_) + "|" + FileSystemHelper::encodeField(academicTrack_);
}

// --- Developer ---
Developer::Developer(int id, const std::string& username, const std::string& fullName,
                     const std::string& email, const std::string& passwordHash, const std::string& createdAt,
                     const std::string& primaryLanguage, const std::string& specialization, int yearsExperience)
    : User(id, username, fullName, email, passwordHash, createdAt),
      primaryLanguage_(primaryLanguage), specialization_(specialization), yearsExperience_(yearsExperience) {}

std::string Developer::getPermissionsSummary() const {
    return "Submit Code, Manage CodeVault Versions, Collaborate in Teams, Run Assessments";
}

void Developer::displayProfile(std::ostream& os) const {
    User::displayProfile(os);
    os << "  Dev Stack  : " << primaryLanguage_ << " | " << specialization_
       << " (" << yearsExperience_ << " yrs)\n";
}

std::string Developer::serialize() const {
    using utils::FileSystemHelper;
    return User::serialize() + "|" + FileSystemHelper::encodeField(primaryLanguage_) + "|" +
           FileSystemHelper::encodeField(specialization_) + "|" + std::to_string(yearsExperience_);
}

// --- Admin ---
Admin::Admin(int id, const std::string& username, const std::string& fullName,
             const std::string& email, const std::string& passwordHash, const std::string& createdAt,
             const std::string& department, int clearanceLevel)
    : User(id, username, fullName, email, passwordHash, createdAt),
      department_(department), clearanceLevel_(clearanceLevel) {}

std::string Admin::getPermissionsSummary() const {
    return "Full System Audit, Configure Assessment Weights, Manage Users & Export Reports";
}

void Admin::displayProfile(std::ostream& os) const {
    User::displayProfile(os);
    os << "  Admin Dept : " << department_ << " (Clearance L" << clearanceLevel_ << ")\n";
}

std::string Admin::serialize() const {
    using utils::FileSystemHelper;
    return User::serialize() + "|" + FileSystemHelper::encodeField(department_) + "|" +
           std::to_string(clearanceLevel_);
}

std::shared_ptr<User> User::deserialize(const std::string& recordLine) {
    auto fields = utils::FileSystemHelper::splitEscapedLine(recordLine, '|');
    if (fields.size() < 8) {
        throw utils::StorageException("Corrupted user record: insufficient fields.");
    }
    const std::string& role = fields[0];
    int id = std::stoi(fields[1]);
    const std::string& username = fields[2];
    const std::string& fullName = fields[3];
    const std::string& email = fields[4];
    const std::string& hash = fields[5];
    const std::string& created = fields[6];
    const std::string& skillsRaw = fields[7];

    std::shared_ptr<User> user;
    if (role == "STUDENT") {
        std::string inst = fields.size() > 8 ? fields[8] : "VIT Pune";
        int sem = fields.size() > 9 ? std::stoi(fields[9]) : 3;
        std::string track = fields.size() > 10 ? fields[10] : "Computer Engineering";
        user = std::make_shared<Student>(id, username, fullName, email, hash, created, inst, sem, track);
    } else if (role == "ADMIN") {
        std::string dept = fields.size() > 8 ? fields[8] : "Computer Engineering";
        int lvl = fields.size() > 9 ? std::stoi(fields[9]) : 3;
        user = std::make_shared<Admin>(id, username, fullName, email, hash, created, dept, lvl);
    } else {
        std::string lang = fields.size() > 8 ? fields[8] : "C++17";
        std::string spec = fields.size() > 9 ? fields[9] : "Systems & OOP";
        int yrs = fields.size() > 10 ? std::stoi(fields[10]) : 1;
        user = std::make_shared<Developer>(id, username, fullName, email, hash, created, lang, spec, yrs);
    }
    deserializeSkills(skillsRaw, *user);
    return user;
}

} // namespace devcollab::user
