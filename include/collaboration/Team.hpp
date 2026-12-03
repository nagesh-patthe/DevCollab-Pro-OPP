#ifndef DEVCOLLAB_TEAM_HPP
#define DEVCOLLAB_TEAM_HPP

#include "collaboration/TeamMember.hpp"

#include <string>
#include <vector>

namespace devcollab::collaboration {

/**
 * @brief Team entity demonstrating Composition (owns TeamMember objects).
 */
class Team {
private:
    static int nextTeamId_;

    int teamId_;
    std::string teamName_;
    std::string projectTitle_;
    std::string leadUsername_;
    std::string createdAt_;
    std::vector<TeamMember> members_;

public:
    Team() = default;
    Team(int id, const std::string& name, const std::string& projectTitle,
         const std::string& leadUsername, const std::string& createdAt);

    static int generateNextId();
    static void syncNextId(int observedId);

    int getTeamId() const { return teamId_; }
    const std::string& getTeamName() const { return teamName_; }
    const std::string& getProjectTitle() const { return projectTitle_; }
    const std::string& getLeadUsername() const { return leadUsername_; }
    const std::string& getCreatedAt() const { return createdAt_; }
    const std::vector<TeamMember>& getMembers() const { return members_; }

    bool hasMember(const std::string& username) const;
    void addMember(const TeamMember& member);
    bool removeMember(const std::string& username);

    std::string serialize() const;
    static Team deserialize(const std::string& line);
};

} // namespace devcollab::collaboration

#endif // DEVCOLLAB_TEAM_HPP
