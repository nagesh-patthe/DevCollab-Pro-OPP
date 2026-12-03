#ifndef DEVCOLLAB_STORAGE_UTILS_HPP
#define DEVCOLLAB_STORAGE_UTILS_HPP

#include <algorithm>
#include <cstddef>
#include <vector>

namespace devcollab::utils {

/**
 * @brief Function template clamping a comparable value within [low, high].
 */
template <typename T>
T clampValue(const T& value, const T& low, const T& high) {
    if (value < low) return low;
    if (value > high) return high;
    return value;
}

/**
 * @brief Function template calculating safe percentage (returns 0.0 when denominator <= 0).
 */
template <typename T>
double calculatePercentage(const T& numerator, const T& denominator) {
    if (denominator <= static_cast<T>(0)) return 0.0;
    return (static_cast<double>(numerator) / static_cast<double>(denominator)) * 100.0;
}

/**
 * @brief Function template computing average over a container using a property extractor.
 */
template <typename Container, typename Extractor>
double computeAverage(const Container& items, Extractor extract) {
    if (items.empty()) return 0.0;
    double total = 0.0;
    for (const auto& item : items) {
        total += static_cast<double>(extract(item));
    }
    return total / static_cast<double>(items.size());
}

/**
 * @brief Function template finding index of first element satisfying predicate (-1 if absent).
 */
template <typename Container, typename Predicate>
int findIndexWhere(const Container& items, Predicate pred) {
    for (size_t i = 0; i < items.size(); ++i) {
        if (pred(items[i])) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

} // namespace devcollab::utils

#endif // DEVCOLLAB_STORAGE_UTILS_HPP
