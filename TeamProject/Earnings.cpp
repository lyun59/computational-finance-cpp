#include "Earnings.h"
#include "DataUtils.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <set>
#include <stdexcept>
#include <utility>

using namespace std;

namespace fre {

// [Member 1 | Henry Dong] Read all earnings, including outliers and known report times.
vector<Stock> readEarnings(const filesystem::path& directory) {
    string line;
    ifstream earnings(directory / "Russell3000EarningsAnnouncements_Q2_2026.csv");
    const vector<string> columns = {"ticker", "date", "period_ending", "estimate",
                                    "reported", "surprise", "surprise%", "report_time"};
    if (!getline(earnings, line)) throw runtime_error("Cannot read the earnings CSV.");
    if (line.compare(0, 3, "\xEF\xBB\xBF") == 0) line.erase(0, 3);
    if (csvRow(line) != columns) throw runtime_error("Unexpected earnings CSV columns.");

    set<string> tickers;
    vector<Stock> stocks;
    while (getline(earnings, line)) {
        if (line.empty()) continue;
        const auto row = csvRow(line);
        if (row.size() != columns.size() || row[0].empty() || !tickers.insert(row[0]).second)
            throw runtime_error("Invalid or duplicate earnings entry.");
        Stock stock;
        stock.ticker = row[0];
        stock.announcement = row[1];
        stock.periodEnding = row[2];
        if (earlierDate(stock.announcement, 0) != stock.announcement ||
            earlierDate(stock.periodEnding, 0) != stock.periodEnding)
            throw runtime_error("Invalid earnings date for " + stock.ticker);
        stock.estimate = number(row[3]);
        stock.reported = number(row[4]);
        stock.surprise = number(row[5]);
        stock.surprisePercent = number(row[6]);
        stock.reportTime = row[7];
        stocks.push_back(move(stock));
    }
    if (tickers.empty()) throw runtime_error("No earnings events loaded.");

    return stocks;
}

// [Member 1 | Henry Dong] Match sectors and apply the original rank/trim/thirds rules.
Groups groupStocks(vector<Stock> allStocks, const filesystem::path& directory,
                   string& firstAnnouncement) {
    map<string, string> sectorByTicker;
    ifstream sectorFile(directory / "sectors.csv");
    string line;
    if (!getline(sectorFile, line) || csvRow(line) != vector<string>{"ticker", "sector"})
        throw runtime_error("Cannot read ticker and sector from sectors.csv.");
    while (getline(sectorFile, line)) {
        const auto row = csvRow(line);
        if (row.size() != 2) throw runtime_error("Invalid sector row.");
        sectorByTicker[row[0]] = row[1];
    }

    Groups groups;
    map<string, vector<Stock>> bySector;
    firstAnnouncement.clear();
    for (auto& stock : allStocks) {
        const auto sector = sectorByTicker.find(stock.ticker);
        stock.sector = sector == sectorByTicker.end() || sector->second.empty() ? "Unknown" : sector->second;
        if (firstAnnouncement.empty() || stock.announcement < firstAnnouncement)
            firstAnnouncement = stock.announcement;
        bySector[stock.sector].push_back(move(stock));
    }
    // [Member 1 | Henry Dong] Rank and trim within each sector before assigning the three groups.
    for (auto& entry : bySector) {
        auto& stocks = entry.second;
        sort(stocks.begin(), stocks.end(), [](const Stock& a, const Stock& b) {
            if (a.surprisePercent == b.surprisePercent) return a.ticker < b.ticker;
            return a.surprisePercent > b.surprisePercent;
        });
        const size_t tail = stocks.size() * 2 / 100;
        const size_t retained = stocks.size() - 2 * tail;
        // Give one extra stock to Meet, or one each to Beat and Miss.
        const size_t beatCount = retained / 3 + (retained % 3 == 2);
        const size_t meetCount = retained / 3 + (retained % 3 == 1);
        for (size_t i = 0; i < stocks.size(); ++i) {
            Stock& stock = stocks[i];
            if (i < tail || i >= stocks.size() - tail) stock.group = Excluded;
            else if (i - tail < beatCount) stock.group = Beat;
            else if (i - tail < beatCount + meetCount) stock.group = Meet;
            else stock.group = Miss;
            const string ticker = stock.ticker;
            groups[stock.group].emplace(ticker, move(stock));
        }
    }
    return groups;
}

// [Member 1 | Henry Dong] Report the same counts for each sector and the full universe.
void showSectors(const Groups& groups) {
    map<string, array<int, 4>> counts;
    array<int, 4> total{};
    for (int group = Beat; group <= Excluded; ++group) {
        for (const auto& entry : groups[group]) {
            ++counts[entry.second.sector][group];
            ++total[group];
        }
    }
    cout << '\n' << left << setw(25) << "Sector" << right << setw(8) << "Total"
         << setw(10) << "Retained" << setw(10) << "Excluded"
         << setw(7) << "Beat" << setw(7) << "Meet" << setw(7) << "Miss" << '\n';
    auto printRow = [](const string& sector, const array<int, 4>& row) {
        const int retained = row[Beat] + row[Meet] + row[Miss];
        cout << left << setw(25) << sector << right << setw(8) << retained + row[Excluded]
             << setw(10) << retained << setw(10) << row[Excluded]
             << setw(7) << row[Beat] << setw(7) << row[Meet] << setw(7) << row[Miss] << '\n';
    };
    for (const auto& entry : counts) printRow(entry.first, entry.second);
    printRow("ALL", total);
}

} // namespace fre
