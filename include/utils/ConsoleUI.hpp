#ifndef DEVCOLLAB_CONSOLE_UI_HPP
#define DEVCOLLAB_CONSOLE_UI_HPP

#include <iostream>
#include <ostream>
#include <string>
#include <vector>

namespace devcollab::utils {

/**
 * @brief Portable terminal formatting & safe input utilities.
 */
class ConsoleUI {
public:
    static void printDivider(char ch = '=', int width = 76);
    static void printBanner();
    static void printSectionHeader(const std::string& title, const std::string& subtitle = "");
    static void printStatus(const std::string& tag, const std::string& message);
    static void printError(const std::string& message);
    static void printWarning(const std::string& message);

    static void printTable(const std::vector<std::string>& headers,
                           const std::vector<std::vector<std::string>>& rows,
                           const std::vector<int>& widths,
                           std::ostream& os = std::cout);
    static std::string makeProgressBar(double percentage, int barWidth = 24);
    static std::string formatDouble(double value, int precision = 2);

    static std::string promptLine(const std::string& label);
    static std::string promptMultilineCode(const std::string& terminator = "END");
    static int promptInt(const std::string& label, int minVal, int maxVal, int defaultOnEof = 0);
    static double promptDouble(const std::string& label, double minVal, double maxVal);
    static bool confirmAction(const std::string& message);
    static void pause();
};

} // namespace devcollab::utils

#endif // DEVCOLLAB_CONSOLE_UI_HPP
