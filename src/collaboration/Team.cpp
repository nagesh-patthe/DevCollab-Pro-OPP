#include "collaboration/Team.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"

#include <algorithm>
#include <sstream>

namespace devcollab::collaboration {

int Team::nextTeamId_ = 5001;

Team::Team(int id, const std::string& name, const std::string& projectTitle,
           const std::string& leadUsername, const std::string& createdAt)
    : teamId_(id), teamName_(name), projectTitle_(projectTitle),
      leadUsername_(leadUsername), createdAt_(createdAt) {
    syncNextId(id);
}

int Team::generateNextId() { return nextTeamId_++; }
void Team::syncNextId(int observedId) {
    if (observedId >= nextTeamId_) nextTeamId_ = observedId + 1;
}

bool Team::hasMember(const std::string& username) const {
    for (const auto& m : members_) {
        if (m.getUsername() == username) return true;
    }
    return false;
}

void Team::addMember(const TeamMember& member) {
    if (hasMember(member.getUsername())) {
        throw utils::ValidationException("User @" + member.getUsername() + " is already a member of team " + teamName_);
    }
    members_.push_back(member);
}

bool Team::removeMember(const std::string& username) {
    auto before = members_.size();
    members_.erase(
        std::remove_if(members_.begin(), members_.end(),
                       [&](const TeamMember& m) { return m.getUsername() == username; }),
        members_.end());
    return members_.size() != before;
}

std::string Team::serialize() const {
    using utils::FileSystemHelper;
    std::ostringstream mStr;
    for (size_t i = 0; i < members_.size(); ++i) {
        if (i > 0) mStr << ";";
        mStr << members_[i].getUsername() << "~" << members_[i].getRoleInTeam() << "~" << members_[i].getJoinedAt();
    }

    std::ostringstream ss;
    ss << teamId_ << "|" << FileSystemHelper::encodeField(teamName_) << "|"
       << FileSystemHelper::encodeField(projectTitle_) << "|"
       << FileSystemHelper::encodeField(leadUsername_) << "|"
       << FileSystemHelper::encodeField(createdAt_) << "|"
       << FileSystemHelper::encodeField(mStr.str());
    return ss.str();
}

Team Team::deserialize(const std::string& line) {
    auto p = utils::FileSystemHelper::splitEscapedLine(line, '|');
    if (p.size() < 5) {
        throw utils::StorageException("Corrupted Team record.");
    }
    Team t(std::stoi(p[0]), p[1], p[2], p[3], p[4]);
    if (p.size() > 5 && !p[5].empty()) {
        std::istringstream iss(p[5]);
        std::string item;
        while (std::getline(iss, item, ';')) {
            auto parts = utils::FileSystemHelper::splitEscapedLine(item, '~');
            if (parts.size() >= 3) {
                t.addMember(TeamMember(parts[0], parts[1], parts[2]));
            }
        }
    }
    return t;
}

} // namespace devcollab::collaboration
