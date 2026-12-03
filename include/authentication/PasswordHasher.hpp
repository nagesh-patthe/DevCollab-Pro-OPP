#ifndef DEVCOLLAB_PASSWORD_HASHER_HPP
#define DEVCOLLAB_PASSWORD_HASHER_HPP

#include <string>

namespace devcollab::authentication {

/**
 * @brief Pure C++17 SHA-256 hashing and salted password verification engine.
 * Eliminates plaintext password storage without requiring third-party crypto dependencies.
 */
class PasswordHasher {
public:
    static std::string sha256(const std::string& input);
    static std::string generateSalt(size_t length = 16);
    static std::string hashPassword(const std::string& plainPassword);
    static bool verifyPassword(const std::string& plainPassword, const std::string& storedSaltedHash);
};

} // namespace devcollab::authentication

#endif // DEVCOLLAB_PASSWORD_HASHER_HPP
