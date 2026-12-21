// [Member 3 | Jing Wang] Independent validation of the supplied ONNX model against observed report times.
#include "AnnouncementTimingModel.h"
#include "Earnings.h"
#include <array>
#include <filesystem>
#include <iomanip>
#include <iostream>
#include <stdexcept>

using namespace std;

int main() {
    try {
        const auto directory = filesystem::canonical("/proc/self/exe").parent_path();
        const auto stocks = fre::readEarnings(directory);
        AnnouncementTimingModel model((directory / "announcement_timing_model.onnx").string());
        int known = 0, successful = 0, agreements = 0, accepted = 0, acceptedAgreements = 0, failures = 0;
        array<array<int, 2>, 2> confusion{};
        cout << "Ticker       Observed       Predicted    Confidence  Accepted  Agreement\n";
        for (const auto& stock : stocks) {
            // The model has exactly two classes; skip unknown or unsupported observed labels.
            const bool before = stock.reportTime == "BeforeMarket" || stock.reportTime == "Before Market";
            const bool after = stock.reportTime == "AfterMarket" || stock.reportTime == "After Market";
            if (!before && !after) continue;
            ++known;
            const string observed = after ? "AfterMarket" : "BeforeMarket";
            try {
                const auto prediction = model.predict(stock.ticker);
                const bool correct = prediction.predictedReportTime == observed;
                const bool use = prediction.confidenceProbability >= 0.65;
                ++successful;
                agreements += correct;
                accepted += use;
                acceptedAgreements += use && correct;
                ++confusion[after][prediction.predictedReportTime == "AfterMarket"];
                cout << left << setw(13) << stock.ticker << setw(15) << observed
                     << setw(15) << prediction.predictedReportTime << right << setw(8)
                     << fixed << setprecision(2) << 100 * prediction.confidenceProbability << "%  "
                     << setw(8) << (use ? "Yes" : "No") << setw(11) << (correct ? "Yes" : "No") << '\n';
            } catch (const exception& error) {
                ++failures;
                cout << stock.ticker << " prediction failed: " << error.what() << '\n';
            }
        }
        if (known == 0) throw runtime_error("No observed before/after-market events.");
        auto printRate = [](const char* label, int numerator, int denominator) {
            cout << label << numerator << '/' << denominator << " (";
            if (denominator) cout << fixed << setprecision(2) << 100.0 * numerator / denominator << '%';
            else cout << "N/A";
            cout << ")\n";
        };
        cout << "\nONNX Model Validation\nKnown report times: " << known
             << "\nSuccessful predictions: " << successful << "\nPrediction failures: " << failures
             << "\nCorrect predictions: " << agreements << "\nIncorrect predictions: " << successful - agreements << '\n';
        printRate("Agreement among successful predictions: ", agreements, successful);
        printRate("Agreement over all known events (failures counted as non-agreements): ", agreements, known);
        printRate("Accepted at >=65% (coverage): ", accepted, known);
        printRate("Agreement among accepted predictions: ", acceptedAgreements, accepted);
        cout << "Low-confidence predictions: " << successful - accepted
             << "\nConfusion matrix (rows observed, columns predicted; Before / After):\n"
             << confusion[0][0] << ' ' << confusion[0][1] << '\n'
             << confusion[1][0] << ' ' << confusion[1][1] << '\n'
             << "Training overlap is unknown. This is descriptive agreement, not independent holdout accuracy.\n";
        return failures ? 2 : 0;
    } catch (const exception& error) {
        cerr << "Model validation failed: " << error.what() << '\n';
        return 1;
    }
}
