#pragma once
#include "Matrix.h"
#include "MarketData.h"
#include <array>
#include <map>
#include <string>
#include <vector>

namespace fre {
// [Member 1 | Henry Dong] Group order is also used by the sector report and result matrix.
enum Group { Beat, Meet, Miss, Excluded };
inline constexpr const char* groupNames[] = {"Beat", "Meet", "Miss", "Excluded"};
// [Member 1 | Henry Dong] Original earnings fields and sector assignment.
class Stock {
public:
    std::string ticker, sector, announcement, periodEnding, reportTime;
    double estimate = 0, reported = 0, surprise = 0, surprisePercent = 0;
    Group group = Excluded;
    // [Member 3 | Jing Wang] Effective timing, event window and return series.
    std::string effectiveTime, timingSource, dayZero, priceError;
    double confidence = -1;
    std::vector<std::string> dates;
    Vector prices, dailyReturns, cumulativeReturns, abnormalReturns;

    void resetWindow();
    std::size_t alignDayZero(const std::vector<std::string>& sessions);
    std::vector<std::string> eventDates(const std::vector<std::string>& sessions,
                                        std::size_t day, int n) const;
    void calculateReturns(const std::vector<std::string>& window,
                          const PriceHistory& history, const PriceHistory& iwv);
};

// [Member 1 | Henry Dong] Keep each group keyed by ticker, including a separate outlier map.
using StockMap = std::map<std::string, Stock>;
using Groups = std::array<StockMap, 4>;
// [Member 3 | Jing Wang] Predict Unknown report times once; observed times take priority.
void setTiming(Groups& groups, const std::filesystem::path& modelPath);
} // namespace fre
