#ifndef DEVCOLLAB_ANALYTICS_DASHBOARD_HPP
#define DEVCOLLAB_ANALYTICS_DASHBOARD_HPP

#include "analytics/StatisticsManager.hpp"

#include <iostream>

namespace devcollab::analytics {

class AnalyticsDashboard {
public:
    static void displayOverview(const PlatformSnapshot& snap, std::ostream& os = std::cout);
    static void displaySDGImpactReport(const PlatformSnapshot& snap, std::ostream& os = std::cout);
};

} // namespace devcollab::analytics

#endif // DEVCOLLAB_ANALYTICS_DASHBOARD_HPP
