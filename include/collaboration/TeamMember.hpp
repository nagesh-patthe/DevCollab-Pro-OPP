#ifndef DEVCOLLAB_TEAM_MEMBER_HPP
#define DEVCOLLAB_TEAM_MEMBER_HPP

#include <string>

namespace devcollab::collaboration {

class TeamMember {
private:
    std::string username_;
    std::string roleInTeam_;
    std::string joinedAt_;

public:
    TeamMember() = default;
    TeamMember(const std::string& username, const std::string& roleInTeam, const std::string& joinedAt)
        : username_(username), roleInTeam_(roleInTeam), joinedAt_(joinedAt) {}

    const std::string& getUsername() const { return username_; }
    const std::string& getRoleInTeam() const { return roleInTeam_; }
    const std::string& getJoinedAt() const { return joinedAt_; }

    void setRoleInTeam(const std::string& role) { roleInTeam_ = role; }
};

} // namespace devcollab::collaboration

#endif // DEVCOLLAB_TEAM_MEMBER_HPP
