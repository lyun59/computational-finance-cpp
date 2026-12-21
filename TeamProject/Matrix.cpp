#include "Matrix.h"
#include <stdexcept>
#include <utility>

using namespace std;

namespace fre {

// Vector operations follow the course HW12 example.
// [Member 4 | Ruihao Wang] HW12 in-place addition for daily sample sums.
Vector& operator+=(Vector& left, const Vector& right) {
    if (left.size() != right.size()) throw invalid_argument("Vector sizes differ.");
    for (size_t i = 0; i < left.size(); ++i) left[i] += right[i];
    return left;
}

// [Member 3 | Jing Wang] HW12 vector subtraction for abnormal returns and path deviations.
Vector operator-(Vector left, const Vector& right) {
    if (left.size() != right.size()) throw invalid_argument("Vector sizes differ.");
    for (size_t i = 0; i < left.size(); ++i) left[i] -= right[i];
    return left;
}

// [Member 4 | Ruihao Wang] HW12 scalar multiplication for equal-weight means.
Vector operator*(double factor, Vector values) {
    for (double& value : values) value *= factor;
    return values;
}

// [Member 4 | Ruihao Wang] Used to restore the first path after centering the sample mean.
Vector operator+(Vector left, const Vector& right) {
    left += right;
    return left;
}

// [Member 4 | Ruihao Wang] Batch normalization of the bootstrap AR sums.
Matrix operator*(double factor, Matrix values) {
    for (auto& row : values) row = factor * std::move(row);
    return values;
}

// [Member 4 | Ruihao Wang] Row-wise subtraction (broadcast), not matrix-matrix subtraction.
Matrix operator-(Matrix values, const Vector& center) {
    for (auto& row : values) row = std::move(row) - center;
    return values;
}

// [Member 4 | Ruihao Wang] Sum along the sample dimension, keeping event-day columns.
Vector columnSum(const Matrix& values) {
    if (values.empty()) throw invalid_argument("Empty sample matrix.");
    Vector total(values.front().size(), 0.0);
    for (const auto& row : values) total += row;
    return total;
}

Vector square(Vector values) {
    for (double& value : values) value *= value;
    return values;
}

} // namespace fre
