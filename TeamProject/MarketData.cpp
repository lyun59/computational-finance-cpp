#include "MarketData.h"
#include "DataUtils.h"
#include <curl/curl.h>
#include <algorithm>
#include <cctype>
#include <chrono>
#include <cstdlib>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <thread>
#include <unistd.h>
#include <utility>

using namespace std;
namespace fre {
namespace {
string marketSymbol(string ticker) {
    if (ticker.empty()) throw invalid_argument("Empty ticker.");
    for (char& c : ticker) {
        if (c == ' ' || c == '.') c = '-';
        if (!isalnum(static_cast<unsigned char>(c)) && c != '-' && c != '_')
            throw invalid_argument("Unsupported ticker: " + ticker);
    }
    return ticker;
}

string readToken() {
    if (const char* token = getenv("EOD_API_TOKEN"); token && *token) return token;
    if (const char* path = getenv("EOD_API_TOKEN_FILE")) {
        ifstream file(path);
        string token;
        if (file >> token) return token;
    }
    throw runtime_error("Set EOD_API_TOKEN or EOD_API_TOKEN_FILE for live prices.");
}

// [Course] Response callback adapted from the EODMarketData example.
size_t saveResponse(char* data, size_t size, size_t count, void* buffer) noexcept {
    const size_t bytes = size * count;
    try {
        static_cast<string*>(buffer)->append(data, bytes);
        return bytes;
    } catch (...) {
        return 0;
    }
}

// [Member 2 | Doris Lee] Validate the requested interval and parse adjusted-close data.
PriceHistory parsePrices(istream& input, const string& symbol, const string& from, const string& to) {
    string line;
    getline(input, line);
    const auto header = csvRow(line);
    const auto priceColumn = find(header.begin(), header.end(), "Adjusted_close") - header.begin();
    if (header.front() != "Date" || priceColumn == static_cast<ptrdiff_t>(header.size()))
        throw PriceError("Missing adjusted close column for " + symbol);
    PriceHistory prices;
    while (getline(input, line)) {
        if (line.empty()) continue;
        const auto row = csvRow(line);
        if (row.size() != header.size()) throw PriceError("Invalid price row for " + symbol);
        double price;
        try { price = number(row[priceColumn]); }
        catch (const exception&) { throw PriceError("Invalid adjusted close for " + symbol + " on " + row[0]); }
        if (!validDate(row[0]) || row[0] < from || row[0] > to || price <= 0 ||
            !prices.emplace(row[0], price).second)
            throw PriceError("Invalid, out-of-range or duplicate price for " + symbol + " on " + row[0]);
    }
    if (input.bad()) throw PriceError("Cannot finish reading prices for " + symbol);
    if (prices.empty()) throw PriceError("No prices for " + symbol);
    return prices;
}

// [Member 2 | Doris Lee] Keep the shipped snapshot unchanged; do not mix it with a live snapshot.
void readCachedPrices(const filesystem::path& path, map<string, PriceHistory>& histories) {
    if (!filesystem::exists(path)) return;
    ifstream file(path);
    string line;
    if (!getline(file, line) || csvRow(line) != vector<string>{"Ticker", "Date", "Adjusted_close"})
        throw runtime_error("Expected Ticker,Date,Adjusted_close in prices.csv.");
    while (getline(file, line)) {
        const auto row = csvRow(line);
        if (row.size() != 3) throw runtime_error("Invalid row in prices.csv.");
        const double price = number(row[2]);
        if (!validDate(row[1]) || price <= 0 || !histories[row[0]].emplace(row[1], price).second)
            throw runtime_error("Invalid or duplicate cache price for " + row[0] + " on " + row[1]);
    }
    if (file.bad()) throw runtime_error("Cannot finish reading prices.csv.");
}

// Write complete cache files before publishing them. A killed process leaves only a .tmp file.
void atomicWrite(const filesystem::path& path, const string& text) {
    const auto temporary = path.string() + ".tmp-" + to_string(getpid());
    try {
        ofstream file(temporary);
        if (!file) throw runtime_error("Cannot create cache file: " + path.string());
        file << text;
        file.close();
        if (!file) throw runtime_error("Cannot finish cache file: " + path.string());
        filesystem::rename(temporary, path);
    } catch (...) {
        error_code ignored;
        filesystem::remove(temporary, ignored);
        throw;
    }
}

bool validSnapshotName(const string& name) {
    return !name.empty() && all_of(name.begin(), name.end(), [](unsigned char c) {
        return isdigit(c) || c == '_' || c == '-';
    });
}

} // namespace

// The course EOD example writes the response into memory through a libcurl callback.
class EODMarketData {
public:
    EODMarketData() : token(readToken()) {
        if (curl_global_init(CURL_GLOBAL_DEFAULT) != CURLE_OK)
            throw runtime_error("Cannot initialize libcurl.");
        handle = curl_easy_init();
        if (!handle) {
            curl_global_cleanup();
            throw runtime_error("Cannot create EOD request.");
        }
        curl_easy_setopt(handle, CURLOPT_WRITEFUNCTION, saveResponse);
        // [Member 2 | Doris Lee] Bound connection and response times for batch requests.
        curl_easy_setopt(handle, CURLOPT_CONNECTTIMEOUT, 10L);
        curl_easy_setopt(handle, CURLOPT_TIMEOUT, 30L);
        curl_easy_setopt(handle, CURLOPT_NOSIGNAL, 1L);
        curl_easy_setopt(handle, CURLOPT_SSL_VERIFYPEER, 1L);
        curl_easy_setopt(handle, CURLOPT_SSL_VERIFYHOST, 2L);
    }

    ~EODMarketData() {
        curl_easy_cleanup(handle);
        curl_global_cleanup();
    }

    EODMarketData(const EODMarketData&) = delete;
    EODMarketData& operator=(const EODMarketData&) = delete;

    // [Member 2 | Doris Lee] Validate the response before saving adjusted closes.
    PriceHistory fetch(const string& symbol, const string& from, const string& to) const {
        unique_ptr<char, decltype(&curl_free)> key(curl_easy_escape(handle, token.c_str(), 0), curl_free);
        if (!key) throw runtime_error("Cannot encode EOD token.");
        const string url = "https://eodhistoricaldata.com/api/eod/" + symbol + ".US?from=" + from
                         + "&to=" + to + "&period=d&fmt=csv&api_token=" + key.get();
        string response;
        curl_easy_setopt(handle, CURLOPT_URL, url.c_str());
        curl_easy_setopt(handle, CURLOPT_WRITEDATA, &response);
        // Retry transient network/server errors, never print the authenticated URL.
        for (int attempt = 0; attempt < 3; ++attempt) {
            response.clear();
            const auto status = curl_easy_perform(handle);
            long code = 0;
            curl_easy_getinfo(handle, CURLINFO_RESPONSE_CODE, &code);
            if (status == CURLE_OK && code == 200) {
                istringstream input(response);
                return parsePrices(input, symbol, from, to);
            }
            if (status == CURLE_OK && (code == 400 || code == 404))
                throw PriceError("No EOD data for " + symbol);
            if (code == 401 || code == 402 || code == 403)
                throw runtime_error("EOD authorization/subscription failure (HTTP " + to_string(code) + ").");
            const bool retry = status != CURLE_OK || code == 429 || code == 500 || code == 502 || code == 503 || code == 504;
            if (!retry || attempt == 2) {
                if (status != CURLE_OK)
                    throw runtime_error(string("EOD request failed: ") + curl_easy_strerror(status));
                throw runtime_error("EOD service returned HTTP " + to_string(code) + ".");
            }
            this_thread::sleep_for(chrono::seconds(attempt + 1));
        }
        throw runtime_error("EOD request exhausted retries.");
    }
private:
    string token;
    CURL* handle = nullptr;
};

// [Member 2 | Doris Lee] MarketData owns a coherent price source for the current process.
MarketData::MarketData(const filesystem::path& directory_, DataMode mode_)
    : directory(directory_), mode(mode_) {}
MarketData::~MarketData() = default;

void MarketData::startSnapshot() {
    to = isoDate(time(nullptr));
    const auto root = directory / "cache";
    filesystem::create_directories(root);
    const string id = from + "_" + to + "_" + to_string(time(nullptr));
    snapshot = root / id;
    // Each forced-live run has a new snapshot. Never reuse old files silently.
    for (int i = 1; !filesystem::create_directory(snapshot); ++i)
        snapshot = root / (id + "-" + to_string(i));
    publishSnapshot = true;
    cout << "Price source: fresh EODHD requests; new cache " << snapshot.filename().string() << '\n';
}

void MarketData::selectSnapshot() {
    const auto root = directory / "cache";
    const auto marker = root / "latest.txt";
    if (filesystem::exists(marker)) {
        ifstream input(marker);
        string name, savedFrom, savedTo, extra;
        if (!(input >> name >> savedFrom >> savedTo) || input >> extra ||
            !validSnapshotName(name) || !validDate(savedFrom) || !validDate(savedTo) ||
            (name.rfind(savedFrom + "_" + savedTo + "_", 0) != 0) || savedFrom != from || savedFrom > savedTo ||
            !filesystem::is_directory(root / name))
            throw runtime_error("Invalid cache/latest.txt. Restore it or remove it to use the bundled CSV.");
        from = savedFrom;
        to = savedTo;
        snapshot = root / name;
        cout << "Price source: saved snapshot " << name << " (" << from << " to " << to << ").\n";
        return;
    }
    // No live snapshot: use the original bundled prices and optional supplementary files.
    map<string, PriceHistory> initial;
    readCachedPrices(directory / "prices.csv", initial);
    const auto iwv = initial.find("IWV");
    if (iwv == initial.end() || iwv->second.empty()) {
        if (mode == DataMode::Offline) throw PriceError("No cached prices for IWV.");
        startSnapshot();
        return;
    }
    to = iwv->second.rbegin()->first;
    histories = move(initial);
    snapshot = root / ("bundled_" + from + "_" + to);
    cout << "Price source: bundled prices.csv through " << to << ".\n";
}

void MarketData::prepare(const string& firstAnnouncement) {
    if (prepared) return;
    from = earlierDate(firstAnnouncement, 140);
    if (mode == DataMode::Live) startSnapshot();
    else selectSnapshot();
    prepared = true;
}

void MarketData::save(const string& symbol, const PriceHistory& prices) {
    filesystem::create_directories(snapshot);
    ostringstream output;
    output << "Date,Adjusted_close\n" << setprecision(17);
    for (const auto& entry : prices) output << entry.first << ',' << entry.second << '\n';
    atomicWrite(snapshot / (symbol + ".csv"), output.str());
    // Publish only after IWV is safely stored; default mode can then resume any missing tickers.
    if (symbol == "IWV" && publishSnapshot) {
        atomicWrite(directory / "cache" / "latest.txt",
                    snapshot.filename().string() + "\n" + from + "\n" + to + "\n");
        publishSnapshot = false;
    }
}

const PriceHistory& MarketData::get(const string& ticker, bool displayOnly) {
    if (!prepared) throw logic_error("Prepare MarketData first.");
    const string symbol = marketSymbol(ticker);
    auto found = histories.find(symbol);
    if (found != histories.end()) return found->second;
    const auto path = snapshot / (symbol + ".csv");
    // Outliers should not require a token when analyzing the shipped snapshot.
    const bool cacheOnly = mode == DataMode::Offline || (displayOnly && mode == DataMode::PreferCache);
    if (mode != DataMode::Live && filesystem::exists(path)) {
        try {
            ifstream file(path);
            auto prices = parsePrices(file, symbol, from, to);
            return histories.emplace(symbol, move(prices)).first->second;
        } catch (const exception&) {
            if (cacheOnly) throw PriceError("Invalid cached prices for " + ticker);
            cerr << "Invalid cache for " << ticker << "; retrieving again.\n";
        }
    }
    if (cacheOnly) throw PriceError("No cached prices for " + ticker);
    if (!eod) eod = make_unique<EODMarketData>();
    auto prices = eod->fetch(symbol, from, to);
    save(symbol, prices);
    return histories.emplace(symbol, move(prices)).first->second;
}

vector<string> MarketData::sessions() {
    vector<string> result;
    for (const auto& entry : get("IWV")) result.push_back(entry.first);
    return result;
}

} // namespace fre
