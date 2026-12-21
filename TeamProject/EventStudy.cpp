#include "EventStudy.h"
#include "Gnuplot.h"
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

namespace fre {

// [Member 5 | Yifan Song] Connect independent modules without duplicating their calculations.
EventStudy::EventStudy(const filesystem::path& directory, DataMode mode)
    : market(directory, mode) {
    groups = groupStocks(readEarnings(directory), directory, firstAnnouncement);
    setTiming(groups, directory / "announcement_timing_model.onnx");
}

void EventStudy::run(int n) {
    if (n < 30 || n > 60) throw invalid_argument("N must be between 30 and 60.");
    eventWindow = 0;
    for (auto& group : groups)
        for (auto& entry : group) entry.second.resetWindow();

    market.prepare(firstAnnouncement);
    const auto& iwv = market.get("IWV");
    const auto sessions = market.sessions();
    cout << "IWV price dates: " << sessions.front() << " to " << sessions.back() << '\n';

    int missing = 0, processed = 0;
    array<int, 3> usable{};
    for (auto& group : groups) {
        for (auto& entry : group) {
            Stock& stock = entry.second;
            const size_t day = stock.alignDayZero(sessions);
            const bool displayOnly = stock.group == Excluded;
            try {
                const auto window = stock.eventDates(sessions, day, n);
                stock.calculateReturns(window, market.get(stock.ticker, displayOnly), iwv);
                if (!displayOnly) ++usable[stock.group];
            } catch (const PriceError& error) {
                stock.priceError = error.what();
                if (!displayOnly) ++missing;
            }
            if (!displayOnly && ++processed % 300 == 0 && market.downloading())
                cout << "Processed " << processed << " stocks.\n";
        }
    }
    // [Member 5 | Yifan Song] Summarize usable counts and the mean CAAR at the end of the window.
    cout << "N=" << n << ", " << 2 * n + 1 << " prices, " << 2 * n << " returns per stock.\n";
    cout << "Retained stocks missing a complete price window: " << missing << '\n';
    results = bootstrap(groups, n);
    eventWindow = n;
    cout << "Group   Usable / Assigned    Mean CAAR at +" << n << '\n';
    for (int group = Beat; group <= Miss; ++group) {
        cout << left << setw(8) << groupNames[group] << right
             << setw(6) << usable[group] << " / " << setw(8) << groups[group].size()
             << setw(19) << fixed << setprecision(8) << results[group][CAARMean].back() << '\n';
    }
    cout << defaultfloat;
}

// [Member 5 | Yifan Song] Search all four maps, including sector outliers.
const Stock& EventStudy::findStock(const string& ticker) const {
    for (const auto& group : groups) {
        const auto stock = group.find(ticker);
        if (stock != group.end()) return stock->second;
    }
    throw invalid_argument("Ticker not found: " + ticker);
}

// [Member 5 | Yifan Song] Keep timing and earnings visible even if a price is missing.
void EventStudy::showStock(const string& ticker) const {
    const Stock& stock = findStock(ticker);
    cout << "\nTicker: " << stock.ticker << " | Sector: " << stock.sector
         << " | Group: " << groupNames[stock.group]
         << "\nAnnouncement date: " << stock.announcement << " | Period ending: " << stock.periodEnding
         << "\nEstimated EPS: " << stock.estimate << " | Reported EPS: " << stock.reported
         << " | Surprise: " << stock.surprise << " | Surprise %: " << stock.surprisePercent
         << "\nReport time: " << stock.reportTime << " | Effective time: " << stock.effectiveTime
         << " (" << stock.timingSource << ')';
    if (stock.confidence >= 0) cout << " | Confidence: " << stock.confidence * 100 << '%';
    cout << "\nDay 0: " << (stock.dayZero.empty() ? "unavailable" : stock.dayZero) << '\n';
    if (stock.group == Excluded)
        cout << "Excluded from bootstrap as a sector surprise outlier.\n";
    if (stock.prices.empty()) {
        cout << (stock.priceError.empty() ? "Run option 1 to load prices." : stock.priceError) << '\n';
        return;
    }

    cout << "Day   Date         Adjusted close     Daily log return  Cumulative return\n"
         << fixed << setprecision(8);
    const int n = static_cast<int>(stock.dates.size()) / 2;
    for (int i = 0; i < static_cast<int>(stock.dates.size()); ++i) {
        cout << setw(4) << i - n << "  " << stock.dates[i] << setw(17) << stock.prices[i];
        if (i == 0) cout << setw(19) << "NA" << setw(19) << 0.0;
        else cout << setw(19) << stock.dailyReturns[i - 1] << setw(19) << stock.cumulativeReturns[i - 1];
        cout << '\n';
    }
    cout << defaultfloat;
}

void EventStudy::showGroup(int group) const { fre::showGroup(results, eventWindow, group); }
void EventStudy::showSectors() const { fre::showSectors(groups); }

// [Member 5 | Yifan Song] Extract the three CAAR vectors; Gnuplot owns the pipe.
void EventStudy::plot() const {
    if (eventWindow == 0) throw runtime_error("Run option 1 before plotting.");
    Vector days(2 * eventWindow);
    for (int i = 0; i < 2 * eventWindow; ++i) days[i] = i - eventWindow + 1;
    Matrix curves;
    for (int group = Beat; group <= Miss; ++group) curves.push_back(results[group][CAARMean]);
    Gnuplot chart(days, 100.0 * curves);
    chart.plot();
}

} // namespace fre
