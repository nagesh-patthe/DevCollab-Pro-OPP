#ifndef DEVCOLLAB_TASK_HPP
#define DEVCOLLAB_TASK_HPP

#include <string>

namespace devcollab::collaboration {

enum class TaskStatus {
    PENDING,
    IN_PROGRESS,
    COMPLETED
};

class Task {
private:
    static int nextTaskId_;

    int taskId_;
    int teamId_;
    std::string title_;
    std::string assignedUsername_;
    int complexity_; // 1=Low, 2=Medium, 3=High
    TaskStatus status_;
    int reviewCount_;
    std::string createdAt_;
    std::string completedAt_;

public:
    Task() = default;
    Task(int id, int teamId, const std::string& title, const std::string& assignee,
         int complexity, TaskStatus status, int reviewCount,
         const std::string& createdAt, const std::string& completedAt = "");

    static int generateNextId();
    static void syncNextId(int observedId);

    int getTaskId() const { return taskId_; }
    int getTeamId() const { return teamId_; }
    const std::string& getTitle() const { return title_; }
    const std::string& getAssignedUsername() const { return assignedUsername_; }
    int getComplexity() const { return complexity_; }
    TaskStatus getStatus() const { return status_; }
    std::string getStatusString() const;
    int getReviewCount() const { return reviewCount_; }
    const std::string& getCreatedAt() const { return createdAt_; }
    const std::string& getCompletedAt() const { return completedAt_; }

    void setStatus(TaskStatus st, const std::string& completedTs = "");
    void incrementReviewCount() { ++reviewCount_; }

    std::string serialize() const;
    static Task deserialize(const std::string& line);
};

} // namespace devcollab::collaboration

#endif // DEVCOLLAB_TASK_HPP
