#pragma once
#include <filesystem>
#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace fre {
// [Member 2 | Doris Lee] Ordered trading dates and adjusted closes.
using PriceHistory = std::map<std::string, double>;
enum class DataMode { PreferCache, Offline, Live };
struct PriceError : std::runtime_error { using std::runtime_error::runtime_error; };
class EODMarketData;

// [Member 2 | Doris Lee] Owns the memory cache and the optional live connection.
class MarketData {
public:
    MarketData(const std::filesystem::path& directory, DataMode mode);
    ~MarketData();
    MarketData(const MarketData&) = delete;
    MarketData& operator=(const MarketData&) = delete;
    void prepare(const std::string& firstAnnouncement);
    const PriceHistory& get(const std::string& ticker, bool displayOnly = false);
    std::vector<std::string> sessions();
    bool downloading() const { return static_cast<bool>(eod); }
private:
    std::filesystem::path directory, snapshot;
    DataMode mode;
    std::map<std::string, PriceHistory> histories;
    std::string from, to;
    std::unique_ptr<EODMarketData> eod;
    bool prepared = false, publishSnapshot = false;
    void startSnapshot();
    void selectSnapshot();
    void save(const std::string& symbol, const PriceHistory& prices);
};
} // namespace fre
