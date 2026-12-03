#include "collaboration/TaskManager.hpp"
#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"
#include "utils/InputValidator.hpp"

namespace devcollab::collaboration {

TaskManager::TaskManager(const std::string& storagePath) : repo_(storagePath) {
    load();
}

void TaskManager::load() {
    repo_.loadFromFile([](const std::string& line) {
        return std::make_shared<Task>(Task::deserialize(line));
    });
}

void TaskManager::save() const {
    repo_.saveToFile([](const Task& t) { return t.serialize(); });
}

std::shared_ptr<Task> TaskManager::assignTask(int teamId, const std::string& title,
                                              const std::string& assignee, int complexity) {
    if (!utils::InputValidator::isNonEmpty(title)) {
        throw utils::ValidationException("Task title cannot be empty.");
    }
    auto t = std::make_shared<Task>(
        Task::generateNextId(),
        teamId,
        utils::InputValidator::trim(title),
        assignee,
        complexity,
        TaskStatus::PENDING,
        0,
        utils::FileSystemHelper::getCurrentTimestamp()
    );
    repo_.add(t);
    save();
    return t;
}

void TaskManager::updateTaskStatus(int taskId, TaskStatus newStatus) {
    auto t = findById(taskId);
    if (!t) {
        throw utils::ValidationException("Task #" + std::to_string(taskId) + " not found.");
    }
    t->setStatus(newStatus);
    save();
}

void TaskManager::recordPeerReview(int taskId) {
    auto t = findById(taskId);
    if (!t) {
        throw utils::ValidationException("Task #" + std::to_string(taskId) + " not found.");
    }
    t->incrementReviewCount();
    save();
}

std::shared_ptr<Task> TaskManager::findById(int taskId) const {
    return repo_.findFirst([&](const Task& t) { return t.getTaskId() == taskId; });
}

std::vector<std::shared_ptr<Task>> TaskManager::getTasksByTeam(int teamId) const {
    return repo_.findAll([&](const Task& t) { return t.getTeamId() == teamId; });
}

std::vector<std::shared_ptr<Task>> TaskManager::getTasksByUser(const std::string& username) const {
    return repo_.findAll([&](const Task& t) { return t.getAssignedUsername() == username; });
}

} // namespace devcollab::collaboration
