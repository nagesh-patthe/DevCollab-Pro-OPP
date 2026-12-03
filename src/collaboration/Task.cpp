#include "collaboration/Task.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/StorageUtils.hpp"

#include <sstream>

namespace devcollab::collaboration {

int Task::nextTaskId_ = 4001;

Task::Task(int id, int teamId, const std::string& title, const std::string& assignee,
           int complexity, TaskStatus status, int reviewCount,
           const std::string& createdAt, const std::string& completedAt)
    : taskId_(id), teamId_(teamId), title_(title), assignedUsername_(assignee),
      complexity_(utils::clampValue(complexity, 1, 3)), status_(status),
      reviewCount_(reviewCount), createdAt_(createdAt), completedAt_(completedAt) {
    syncNextId(id);
}

int Task::generateNextId() { return nextTaskId_++; }
void Task::syncNextId(int observedId) {
    if (observedId >= nextTaskId_) nextTaskId_ = observedId + 1;
}

std::string Task::getStatusString() const {
    switch (status_) {
        case TaskStatus::PENDING:     return "PENDING";
        case TaskStatus::IN_PROGRESS: return "IN_PROGRESS";
        case TaskStatus::COMPLETED:   return "COMPLETED";
    }
    return "PENDING";
}

void Task::setStatus(TaskStatus st, const std::string& completedTs) {
    status_ = st;
    if (st == TaskStatus::COMPLETED) {
        completedAt_ = completedTs.empty() ? utils::FileSystemHelper::getCurrentTimestamp() : completedTs;
    } else {
        completedAt_.clear();
    }
}

std::string Task::serialize() const {
    using utils::FileSystemHelper;
    std::ostringstream ss;
    ss << taskId_ << "|" << teamId_ << "|"
       << FileSystemHelper::encodeField(title_) << "|"
       << FileSystemHelper::encodeField(assignedUsername_) << "|"
       << complexity_ << "|" << static_cast<int>(status_) << "|"
       << reviewCount_ << "|"
       << FileSystemHelper::encodeField(createdAt_) << "|"
       << FileSystemHelper::encodeField(completedAt_);
    return ss.str();
}

Task Task::deserialize(const std::string& line) {
    auto p = utils::FileSystemHelper::splitEscapedLine(line, '|');
    if (p.size() < 8) {
        throw utils::StorageException("Corrupted Task record.");
    }
    int statusInt = std::stoi(p[5]);
    TaskStatus st = TaskStatus::PENDING;
    if (statusInt == 1) st = TaskStatus::IN_PROGRESS;
    else if (statusInt == 2) st = TaskStatus::COMPLETED;

    return Task(
        std::stoi(p[0]),
        std::stoi(p[1]),
        p[2],
        p[3],
        std::stoi(p[4]),
        st,
        std::stoi(p[6]),
        p[7],
        p.size() > 8 ? p[8] : ""
    );
}

} // namespace devcollab::collaboration
