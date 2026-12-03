#include "codevault/StorageAnalyzer.hpp"
#include "utils/StorageUtils.hpp"

namespace devcollab::codevault {

StorageStats StorageAnalyzer::analyze(const std::vector<Version>& versions) {
    StorageStats st;
    st.totalVersions = versions.size();
    for (const auto& v : versions) {
        if (v.isBaseline()) ++st.baselineCount;
        else ++st.deltaCount;

        st.fullVersionBytes += v.getRawBytes();
        st.actualStoredBytes += v.getStoredBytes();
    }

    if (st.fullVersionBytes > st.actualStoredBytes) {
        st.bytesSaved = st.fullVersionBytes - st.actualStoredBytes;
    } else {
        st.bytesSaved = 0;
    }
    st.compressionRatioPct = utils::calculatePercentage(st.bytesSaved, st.fullVersionBytes);
    return st;
}

} // namespace devcollab::codevault
