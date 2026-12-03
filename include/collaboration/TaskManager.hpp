#ifndef DEVCOLLAB_TASK_MANAGER_HPP
#define DEVCOLLAB_TASK_MANAGER_HPP

#include "collaboration/Task.hpp"
#include "utils/Repository.hpp"

#include <memory>
#include <string>
#include <vector>

namespace devcollab::collaboration {

class TaskManager {
private:
    utils::Repository<Task> repo_;

public:
    explicit TaskManager(const std::string& storagePath = "data/tasks.dat");

    void load();
    void save() const;

    std::shared_ptr<Task> assignTask(int teamId, const std::string& title,
                                     const std::string& assignee, int complexity = 2);
    void updateTaskStatus(int taskId, TaskStatus newStatus);
    void recordPeerReview(int taskId);

    std::vector<std::shared_ptr<Task>> getTasksByTeam(int teamId) const;
    std::vector<std::shared_ptr<Task>> getTasksByUser(const std::string& username) const;
    std::shared_ptr<Task> findById(int taskId) const;
    const std::vector<std::shared_ptr<Task>>& getAllTasks() const { return repo_.getAll(); }
};

} // namespace devcollab::collaboration

#endif // DEVCOLLAB_TASK_MANAGER_HPP
