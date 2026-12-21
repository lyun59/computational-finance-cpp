#pragma once
#include "Earnings.h"
#include "MarketData.h"
#include "Bootstrap.h"

namespace fre {
// [Member 5 | Yifan Song] Controller for the same six menu options as v2.
class EventStudy {
public:
    EventStudy(const std::filesystem::path& directory, DataMode mode);
    void run(int n);
    void showStock(const std::string& ticker) const;
    void showGroup(int group) const;
    void showSectors() const;
    void plot() const;
private:
    Groups groups;
    MarketData market;
    ResultMatrix results;
    std::string firstAnnouncement;
    int eventWindow = 0;
    const Stock& findStock(const std::string& ticker) const;
};
} // namespace fre
