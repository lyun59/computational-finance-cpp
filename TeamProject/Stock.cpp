#include "Stock.h"
#ifndef OBSERVED_TIMES_ONLY
#include "AnnouncementTimingModel.h"
#endif
#include <algorithm>
#include <cmath>
#include <iostream>
#include <memory>
#include <utility>

using namespace std;

namespace fre {

// [Member 3 | Jing Wang] Align both series on IWV dates before computing returns.
void Stock::calculateReturns(const vector<string>& window, const PriceHistory& history,
                             const PriceHistory& iwv) {
    Vector stockPrices;
    for (const auto& day : window) {
        const auto price = history.find(day);
        if (price == history.end()) throw PriceError("Missing adjusted close on " + day);
        stockPrices.push_back(price->second);
    }

    Vector marketReturns(window.size() - 1);
    dailyReturns.resize(window.size() - 1);
    cumulativeReturns.resize(window.size() - 1);
    for (size_t i = 1; i < window.size(); ++i) {
        dailyReturns[i - 1] = log(stockPrices[i]) - log(stockPrices[i - 1]);
        marketReturns[i - 1] = log(iwv.at(window[i])) - log(iwv.at(window[i - 1]));
        cumulativeReturns[i - 1] = stockPrices[i] / stockPrices.front() - 1.0;
    }
    abnormalReturns = dailyReturns - marketReturns;
    dates = window;
    prices = move(stockPrices);
}
// [Member 3 | Jing Wang] Observed times take priority. Reuse one model for unknown releases.
void setTiming(Groups& groups, const filesystem::path& modelPath) {
#ifdef OBSERVED_TIMES_ONLY
    // The portfolio demo supplies every release time and needs no ONNX runtime.
    (void)modelPath;
    for (auto& group : groups) {
        for (auto& entry : group) {
            Stock& stock = entry.second;
            if (stock.reportTime == "Unknown") throw runtime_error("Demo requires observed times.");
            stock.effectiveTime = stock.reportTime;
            stock.timingSource = "observed";
        }
    }
#else
    unique_ptr<AnnouncementTimingModel> model;
    try {
        model = make_unique<AnnouncementTimingModel>(modelPath.string());
        cout << "ONNX timing model loaded successfully.\n";
    } catch (const exception&) {
        cerr << "Timing model unavailable. Unknown times use the announcement day.\n";
    }
    for (auto& group : groups) {
        for (auto& entry : group) {
            Stock& stock = entry.second;
            stock.effectiveTime = stock.reportTime;
            stock.timingSource = "observed";
            if (stock.reportTime != "Unknown") continue;

            stock.effectiveTime = "BeforeMarket";
            stock.timingSource = "fallback";
            if (!model) continue;
            try {
                const auto prediction = model->predict(stock.ticker);
                stock.confidence = prediction.confidenceProbability;
                if (stock.confidence >= 0.65) {
                    stock.effectiveTime = prediction.predictedReportTime;
                    stock.timingSource = "model";
                }
            } catch (const exception&) {
                // Keep the announcement-day fallback for this ticker.
            }
        }
    }
#endif
}

// [Member 3 | Jing Wang] Prepare an independent event window for each requested N.
void Stock::resetWindow() {
    dayZero.clear();
    priceError.clear();
    dates.clear();
    prices.clear();
    dailyReturns.clear();
    cumulativeReturns.clear();
    abnormalReturns.clear();
}

size_t Stock::alignDayZero(const vector<string>& sessions) {
    auto day = lower_bound(sessions.begin(), sessions.end(), announcement);
    const bool afterMarket = effectiveTime == "AfterMarket" || effectiveTime == "After Market";
    if (day != sessions.end() && *day == announcement && afterMarket) ++day;
    dayZero = day == sessions.end() ? "" : *day;
    return static_cast<size_t>(day - sessions.begin());
}

vector<string> Stock::eventDates(const vector<string>& sessions, size_t day, int n) const {
    if (day >= sessions.size() || day < static_cast<size_t>(n) ||
        sessions.size() - day <= static_cast<size_t>(n))
        throw PriceError("Insufficient IWV sessions for the event window.");
    return vector<string>(sessions.begin() + day - n, sessions.begin() + day + n + 1);
}

} // namespace fre
