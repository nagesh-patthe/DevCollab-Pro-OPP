#ifndef DEVCOLLAB_TEAM_MANAGER_HPP
#define DEVCOLLAB_TEAM_MANAGER_HPP

#include "collaboration/Team.hpp"
#include "user/UserManager.hpp"
#include "utils/Repository.hpp"

#include <memory>
#include <string>
#include <vector>

namespace devcollab::collaboration {

class TeamManager {
private:
    utils::Repository<Team> repo_;
    user::UserManager& userManager_; // Association with UserManager

public:
    TeamManager(user::UserManager& userManager, const std::string& storagePath = "data/teams.dat");

    void load();
    void save() const;

    std::shared_ptr<Team> createTeam(const std::string& name, const std::string& projectTitle,
                                     const std::string& leadUsername);
    void addMember(int teamId, const std::string& username, const std::string& roleInTeam);
    void removeMember(int teamId, const std::string& username);

    std::shared_ptr<Team> findById(int teamId) const;
    std::shared_ptr<Team> findByName(const std::string& name) const;
    const std::vector<std::shared_ptr<Team>>& getAllTeams() const { return repo_.getAll(); }
    size_t getTeamCount() const { return repo_.count(); }
};

} // namespace devcollab::collaboration

#endif // DEVCOLLAB_TEAM_MANAGER_HPP
