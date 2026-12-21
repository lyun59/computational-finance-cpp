#pragma once
#include "Stock.h"

namespace fre {
// [Member 4 | Ruihao Wang] Fixed assignment parameters and 3 x 4 vectors of length 2N.
inline constexpr int samples = 1000;
inline constexpr int stocksPerSample = 30;
enum Metric { AARMean, AARStd, CAARMean, CAARStd };
using ResultMatrix = std::array<std::array<Vector, 4>, 3>;
ResultMatrix bootstrap(const Groups& groups, int n);
void showGroup(const ResultMatrix& results, int eventWindow, int group);
} // namespace fre
