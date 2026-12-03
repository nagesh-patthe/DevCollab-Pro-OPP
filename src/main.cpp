#include "utils/Application.hpp"
#include "utils/AppException.hpp"

#include <iostream>

int main() {
    try {
        devcollab::utils::DevCollabApp app("data");
        app.run();
        return 0;
    } catch (const devcollab::utils::AppException& ex) {
        std::cerr << "[FATAL APP ERROR] " << ex.getErrorCode() << ": " << ex.what() << "\n";
        return 1;
    } catch (const std::exception& ex) {
        std::cerr << "[FATAL ERROR] " << ex.what() << "\n";
        return 1;
    }
}
