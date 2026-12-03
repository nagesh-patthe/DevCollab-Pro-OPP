#include "collaboration/TeamManager.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/InputValidator.hpp"

namespace devcollab::collaboration {

TeamManager::TeamManager(user::UserManager& userManager, const std::string& storagePath)
    : repo_(storagePath), userManager_(userManager) {
    load();
}

void TeamManager::load() {
    repo_.loadFromFile([](const std::string& line) {
        return std::make_shared<Team>(Team::deserialize(line));
    });
}

void TeamManager::save() const {
    repo_.saveToFile([](const Team& t) { return t.serialize(); });
}

std::shared_ptr<Team> TeamManager::createTeam(const std::string& name, const std::string& projectTitle,
                                              const std::string& leadUsername) {
    std::string cleanName = utils::InputValidator::trim(name);
    if (cleanName.empty()) {
        throw utils::ValidationException("Team name cannot be empty.");
    }
    if (findByName(cleanName)) {
        throw utils::ValidationException("Team already exists: " + cleanName);
    }
    if (!userManager_.exists(leadUsername)) {
        throw utils::ValidationException("Team lead user does not exist: @" + leadUsername);
    }

    std::string now = utils::FileSystemHelper::getCurrentTimestamp();
    auto team = std::make_shared<Team>(
        Team::generateNextId(),
        cleanName,
        utils::InputValidator::trim(projectTitle),
        leadUsername,
        now
    );
    team->addMember(TeamMember(leadUsername, "Team Lead", now));
    repo_.add(team);
    save();
    return team;
}

void TeamManager::addMember(int teamId, const std::string& username, const std::string& roleInTeam) {
    auto team = findById(teamId);
    if (!team) {
        throw utils::ValidationException("Team #" + std::to_string(teamId) + " not found.");
    }
    if (!userManager_.exists(username)) {
        throw utils::ValidationException("User does not exist: @" + username);
    }
    std::string role = utils::InputValidator::isNonEmpty(roleInTeam) ? roleInTeam : "Contributor";
    team->addMember(TeamMember(username, role, utils::FileSystemHelper::getCurrentTimestamp()));
    save();
}

void TeamManager::removeMember(int teamId, const std::string& username) {
    auto team = findById(teamId);
    if (!team) {
        throw utils::ValidationException("Team #" + std::to_string(teamId) + " not found.");
    }
    if (team->getLeadUsername() == username) {
        throw utils::ValidationException("Cannot remove team lead @" + username + " from team.");
    }
    if (!team->removeMember(username)) {
        throw utils::ValidationException("User @" + username + " is not in this team.");
    }
    save();
}

std::shared_ptr<Team> TeamManager::findById(int teamId) const {
    return repo_.findFirst([&](const Team& t) { return t.getTeamId() == teamId; });
}

std::shared_ptr<Team> TeamManager::findByName(const std::string& name) const {
    std::string clean = utils::InputValidator::trim(name);
    return repo_.findFirst([&](const Team& t) { return t.getTeamName() == clean; });
}

} // namespace devcollab::collaboration
