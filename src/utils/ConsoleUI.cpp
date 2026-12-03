#include "utils/ConsoleUI.hpp"
#include "utils/InputValidator.hpp"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>

namespace devcollab::utils {

void ConsoleUI::printDivider(char ch, int width) {
    std::cout << std::string(static_cast<size_t>(width), ch) << "\n";
}

void ConsoleUI::printBanner() {
    std::cout << "\n";
    printDivider('=', 60);
    std::cout << "                   DEVCOLLAB PRO 2.0\n";
    std::cout << "       Intelligent Developer Assessment Platform\n";
    std::cout << "   C++17 OOP Edition | Group SY06, Dept. of CE, VIT Pune\n";
    printDivider('=', 60);
}

void ConsoleUI::printSectionHeader(const std::string& title, const std::string& subtitle) {
    std::cout << "\n";
    printDivider('-', 76);
    std::cout << "  " << title << "\n";
    if (!subtitle.empty()) {
        std::cout << "  " << subtitle << "\n";
    }
    printDivider('-', 76);
}

void ConsoleUI::printStatus(const std::string& tag, const std::string& message) {
    std::cout << "  [" << tag << "] " << message << "\n";
}

void ConsoleUI::printError(const std::string& message) {
    std::cout << "  [ERROR] " << message << "\n";
}

void ConsoleUI::printWarning(const std::string& message) {
    std::cout << "  [WARN] " << message << "\n";
}

void ConsoleUI::printTable(const std::vector<std::string>& headers,
                           const std::vector<std::vector<std::string>>& rows,
                           const std::vector<int>& widths,
                           std::ostream& os) {
    auto printBorder = [&]() {
        os << "  +";
        for (int w : widths) {
            os << std::string(static_cast<size_t>(w + 2), '-') << "+";
        }
        os << "\n";
    };

    auto clip = [](const std::string& s, int w) {
        if (static_cast<int>(s.size()) <= w) return s;
        if (w <= 3) return s.substr(0, static_cast<size_t>(w));
        return s.substr(0, static_cast<size_t>(w - 3)) + "...";
    };

    printBorder();
    os << "  |";
    for (size_t i = 0; i < headers.size() && i < widths.size(); ++i) {
        os << " " << std::left << std::setw(widths[i]) << clip(headers[i], widths[i]) << " |";
    }
    os << "\n";
    printBorder();

    for (const auto& row : rows) {
        os << "  |";
        for (size_t i = 0; i < widths.size(); ++i) {
            std::string val = i < row.size() ? row[i] : "";
            os << " " << std::left << std::setw(widths[i]) << clip(val, widths[i]) << " |";
        }
        os << "\n";
    }
    printBorder();
}

std::string ConsoleUI::makeProgressBar(double percentage, int barWidth) {
    double pct = std::max(0.0, std::min(100.0, percentage));
    int filled = static_cast<int>((pct / 100.0) * barWidth + 0.5);
    std::ostringstream ss;
    ss << "[" << std::string(static_cast<size_t>(filled), '#')
       << std::string(static_cast<size_t>(barWidth - filled), '-') << "] "
       << std::fixed << std::setprecision(1) << pct << "%";
    return ss.str();
}

std::string ConsoleUI::formatDouble(double value, int precision) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(precision) << value;
    return ss.str();
}

std::string ConsoleUI::promptLine(const std::string& label) {
    std::cout << "  " << label;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "";
    }
    return InputValidator::trim(line);
}

std::string ConsoleUI::promptMultilineCode(const std::string& terminator) {
    std::cout << "  Paste/enter source code (type '" << terminator << "' on a new line to finish):\n";
    std::ostringstream out;
    std::string line;
    bool first = true;
    while (std::getline(std::cin, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line == terminator) break;
        if (!first) out << "\n";
        out << line;
        first = false;
    }
    return out.str();
}

int ConsoleUI::promptInt(const std::string& label, int minVal, int maxVal, int defaultOnEof) {
    while (true) {
        std::cout << "  " << label;
        std::string raw;
        if (!std::getline(std::cin, raw)) {
            return defaultOnEof;
        }
        raw = InputValidator::trim(raw);
        if (raw.empty()) {
            printError("Input cannot be empty. Enter a number between " +
                       std::to_string(minVal) + " and " + std::to_string(maxVal) + ".");
            continue;
        }
        try {
            size_t idx = 0;
            int val = std::stoi(raw, &idx);
            if (idx != raw.size() || val < minVal || val > maxVal) {
                printError("Invalid choice. Enter an integer between " +
                           std::to_string(minVal) + " and " + std::to_string(maxVal) + ".");
                continue;
            }
            return val;
        } catch (...) {
            printError("Invalid integer format.");
        }
    }
}

double ConsoleUI::promptDouble(const std::string& label, double minVal, double maxVal) {
    while (true) {
        std::cout << "  " << label;
        std::string raw;
        if (!std::getline(std::cin, raw)) {
            return minVal;
        }
        raw = InputValidator::trim(raw);
        try {
            size_t idx = 0;
            double val = std::stod(raw, &idx);
            if (idx != raw.size() || val < minVal || val > maxVal) {
                printError("Enter a numeric value between " + formatDouble(minVal, 1) +
                           " and " + formatDouble(maxVal, 1) + ".");
                continue;
            }
            return val;
        } catch (...) {
            printError("Invalid number format.");
        }
    }
}

bool ConsoleUI::confirmAction(const std::string& message) {
    std::string ans = promptLine(message + " (y/N): ");
    ans = InputValidator::toLower(ans);
    return ans == "y" || ans == "yes";
}

void ConsoleUI::pause() {
    if (std::cin.eof()) return;
    std::cout << "\n  Press ENTER to continue...";
    std::string dummy;
    std::getline(std::cin, dummy);
}

} // namespace devcollab::utils
