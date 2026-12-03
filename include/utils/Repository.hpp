#ifndef DEVCOLLAB_REPOSITORY_HPP
#define DEVCOLLAB_REPOSITORY_HPP

#include "utils/AppException.hpp"
#include "utils/FileSystemHelper.hpp"

#include <algorithm>
#include <functional>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace devcollab::utils {

/**
 * @brief Generic class template providing persistent CRUD repository storage for domain entities.
 * Supports automatic backup files and clean filtering.
 */
template <typename T>
class Repository {
private:
    std::vector<std::shared_ptr<T>> items_;
    std::string storagePath_;

public:
    explicit Repository(const std::string& storagePath = "") : storagePath_(storagePath) {}
    virtual ~Repository() = default;

    void setStoragePath(const std::string& path) { storagePath_ = path; }
    const std::string& getStoragePath() const { return storagePath_; }

    void add(const std::shared_ptr<T>& item) {
        if (!item) {
            throw ValidationException("Cannot insert null entity into repository.");
        }
        items_.push_back(item);
    }

    bool removeWhere(const std::function<bool(const T&)>& predicate) {
        auto before = items_.size();
        items_.erase(
            std::remove_if(items_.begin(), items_.end(),
                           [&](const std::shared_ptr<T>& ptr) { return ptr && predicate(*ptr); }),
            items_.end());
        return items_.size() != before;
    }

    std::shared_ptr<T> findFirst(const std::function<bool(const T&)>& predicate) const {
        for (const auto& item : items_) {
            if (item && predicate(*item)) {
                return item;
            }
        }
        return nullptr;
    }

    std::vector<std::shared_ptr<T>> findAll(const std::function<bool(const T&)>& predicate) const {
        std::vector<std::shared_ptr<T>> matched;
        for (const auto& item : items_) {
            if (item && predicate(*item)) {
                matched.push_back(item);
            }
        }
        return matched;
    }

    const std::vector<std::shared_ptr<T>>& getAll() const { return items_; }
    size_t count() const { return items_.size(); }
    void clear() { items_.clear(); }

    void saveToFile(const std::function<std::string(const T&)>& serializer) const {
        if (storagePath_.empty()) return;
        std::ostringstream out;
        for (const auto& item : items_) {
            if (item) {
                out << serializer(*item) << "\n";
            }
        }
        FileSystemHelper::writeFile(storagePath_, out.str(), true);
    }

    void loadFromFile(const std::function<std::shared_ptr<T>(const std::string&)>& deserializer) {
        if (storagePath_.empty() || !FileSystemHelper::fileExists(storagePath_)) {
            return;
        }
        std::string content = FileSystemHelper::readFile(storagePath_);
        items_.clear();
        std::istringstream in(content);
        std::string line;
        while (std::getline(in, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()) continue;
            auto entity = deserializer(line);
            if (entity) {
                items_.push_back(entity);
            }
        }
    }
};

} // namespace devcollab::utils

#endif // DEVCOLLAB_REPOSITORY_HPP
