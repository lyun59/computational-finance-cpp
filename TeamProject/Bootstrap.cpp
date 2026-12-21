#include "Bootstrap.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <stdexcept>
#include <utility>

using namespace std;

namespace fre {

namespace {
// [Member 4 | Ruihao Wang] Same centered, two-pass sample statistics as v2, using matrix/vector operations.
pair<Vector, Vector> meanAndStd(const Matrix& paths) {
    if (paths.size() < 2) throw invalid_argument("At least two samples are required.");
    const Vector& first = paths.front();
    Vector mean = (1.0 / paths.size()) * columnSum(paths - first) + first;
    Vector sd(mean.size(), 0.0);
    for (const auto& deviation : paths - mean) sd += square(deviation);
    for (double& value : sd) value = sqrt(value / (paths.size() - 1));
    return {mean, sd};
}
} // namespace

// [Member 4 | Ruihao Wang] Sample each group with replacement and store daily AAR and CAAR statistics.
ResultMatrix bootstrap(const Groups& groups, int n) {
    ResultMatrix output;
    mt19937_64 generator(68832026);
    for (int group = Beat; group <= Miss; ++group) {
        vector<const Vector*> pool;
        for (const auto& entry : groups[group]) {
            if (!entry.second.abnormalReturns.empty()) pool.push_back(&entry.second.abnormalReturns);
        }
        if (pool.size() < stocksPerSample)
            throw runtime_error(string("Fewer than 30 usable stocks in ") + groupNames[group] + ".");

        uniform_int_distribution<size_t> draw(0, pool.size() - 1);
        Matrix aarPaths, caarPaths;
        aarPaths.reserve(samples);
        caarPaths.reserve(samples);
        for (int i = 0; i < samples; ++i) {
            Vector sum(2 * n, 0);
            for (int j = 0; j < stocksPerSample; ++j) sum += *pool[draw(generator)];
            aarPaths.push_back(move(sum));
        }
        // Normalize all 1,000 sample paths using the actual Matrix operator.
        aarPaths = (1.0 / stocksPerSample) * move(aarPaths);
        for (const auto& aar : aarPaths) {
            Vector caar(aar.size());
            partial_sum(aar.begin(), aar.end(), caar.begin());
            caarPaths.push_back(move(caar));
        }
        auto [aarMean, aarStd] = meanAndStd(aarPaths);
        auto [caarMean, caarStd] = meanAndStd(caarPaths);
        output[group] = {move(aarMean), move(aarStd), move(caarMean), move(caarStd)};
    }
    return output;
}

// [Member 4 | Ruihao Wang] Report the daily means, sample deviations, t-statistics and intervals.
void showGroup(const ResultMatrix& results, int eventWindow, int group) {
    if (group < 1 || group > 3) throw invalid_argument("Choose a group from 1 to 3.");
    if (eventWindow == 0) throw runtime_error("Run option 1 before showing statistics.");
    const auto& row = results[group - 1];
    cout << '\n' << groupNames[group - 1] << " (" << samples << " bootstrap samples)\n";
    for (int metric : {AARMean, CAARMean}) {
        cout << (metric == AARMean ? "AAR" : "CAAR")
             << "\n Day         Mean            SD        t-stat      CI lower      CI upper\n";
        for (int i = 0; i < 2 * eventWindow; ++i) {
            const double mean = row[metric][i], sd = row[metric + 1][i];
            cout << fixed << setprecision(10) << setw(4) << i - eventWindow + 1
                 << setw(14) << mean << setw(14) << sd;
            if (sd > 0) cout << setw(14) << mean / sd;
            else cout << setw(14) << "NA";
            cout << setw(14) << mean - 1.96 * sd << setw(14) << mean + 1.96 * sd << '\n';
        }
    }
    cout << defaultfloat;
}

} // namespace fre
