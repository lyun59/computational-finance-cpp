#pragma once
#include <ctime>
#include <string>
#include <vector>

namespace fre {
// [Member 1 | Henry Dong] CSV and numeric fields.
std::vector<std::string> csvRow(std::string line);
double number(const std::string& text);
// [Member 2 | Doris Lee] Trading dates and request boundaries.
std::string isoDate(std::time_t time);
std::string earlierDate(const std::string& date, int days);
bool validDate(const std::string& date);
} // namespace fre
