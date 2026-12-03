#ifndef DEVCOLLAB_APP_EXCEPTION_HPP
#define DEVCOLLAB_APP_EXCEPTION_HPP

#include <stdexcept>
#include <string>

namespace devcollab::utils {

/**
 * @brief Base exception class for all DevCollab Pro 2.0 domain errors.
 */
class AppException : public std::runtime_error {
private:
    std::string errorCode_;

public:
    AppException(const std::string& message, const std::string& errorCode = "ERR_GENERAL");
    virtual ~AppException() noexcept = default;

    const std::string& getErrorCode() const noexcept;
};

class AuthException : public AppException {
public:
    explicit AuthException(const std::string& message);
};

class ValidationException : public AppException {
public:
    explicit ValidationException(const std::string& message);
};

class StorageException : public AppException {
public:
    explicit StorageException(const std::string& message);
};

class CorruptedPatchException : public AppException {
public:
    explicit CorruptedPatchException(const std::string& message);
};

} // namespace devcollab::utils

#endif // DEVCOLLAB_APP_EXCEPTION_HPP
