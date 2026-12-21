#include "DataUtils.h"
#include <cmath>
#include <iomanip>
#include <sstream>
#include <stdexcept>

using namespace std;

namespace fre {

// [Member 1 | Henry Dong] Shared parsing for quoted CSV fields and finite numbers.
vector<string> csvRow(string line) {
    if (!line.empty() && line.back() == '\r') line.pop_back();
    vector<string> fields;
    string field;
    bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        const char c = line[i];
        if (c == '"') {
            if (quoted && i + 1 < line.size() && line[i + 1] == '"') {
                field += '"';
                ++i;
            } else {
                quoted = !quoted;
            }
        }
        else if (c == ',' && !quoted) {
            fields.push_back(field);
            field.clear();
        }
        else {
            field += c;
        }
    }
    if (quoted) throw runtime_error("Unclosed quote in CSV row.");
    fields.push_back(field);
    return fields;
}

double number(const string& text) {
    size_t end = 0;
    const double value = stod(text, &end);
    if (end != text.size() || !isfinite(value)) throw invalid_argument("Invalid CSV number.");
    return value;
}

// [Member 2 | Doris Lee] Convert dates and derive the first day to request.
string isoDate(time_t time) {
    tm utc{};
    gmtime_r(&time, &utc);
    char date[11];
    strftime(date, sizeof(date), "%Y-%m-%d", &utc);
    return date;
}

string earlierDate(const string& date, int days) {
    tm time{};
    istringstream input(date);
    if (!(input >> get_time(&time, "%Y-%m-%d")))
        throw runtime_error("Invalid announcement date.");
    time.tm_mday -= days;
    return isoDate(timegm(&time));
}

bool validDate(const string& date) {
    try { return date.size() == 10 && earlierDate(date, 0) == date; }
    catch (const exception&) { return false; }
}

} // namespace fre
