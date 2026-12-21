#pragma once
#include "Stock.h"

namespace fre {
// [Member 1 | Henry Dong] Read the original financial data; also used by validate_model.
std::vector<Stock> readEarnings(const std::filesystem::path& directory);
Groups groupStocks(std::vector<Stock> stocks, const std::filesystem::path& directory,
                   std::string& firstAnnouncement);
void showSectors(const Groups& groups);
} // namespace fre
