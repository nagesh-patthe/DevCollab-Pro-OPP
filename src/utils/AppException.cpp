#include "utils/AppException.hpp"

namespace devcollab::utils {

AppException::AppException(const std::string& message, const std::string& errorCode)
    : std::runtime_error(message), errorCode_(errorCode) {}

const std::string& AppException::getErrorCode() const noexcept {
    return errorCode_;
}

AuthException::AuthException(const std::string& message)
    : AppException(message, "ERR_AUTH") {}

ValidationException::ValidationException(const std::string& message)
    : AppException(message, "ERR_VALIDATION") {}

StorageException::StorageException(const std::string& message)
    : AppException(message, "ERR_STORAGE") {}

CorruptedPatchException::CorruptedPatchException(const std::string& message)
    : AppException(message, "ERR_CORRUPTED_PATCH") {}

} // namespace devcollab::utils
