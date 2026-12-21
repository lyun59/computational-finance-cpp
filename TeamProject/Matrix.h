#pragma once
#include <vector>

namespace fre {
// [Member 3 | Jing Wang] HW12: a time series of prices or returns.
using Vector = std::vector<double>;
Vector operator-(Vector left, const Vector& right);
// [Member 4 | Ruihao Wang] HW12: rows are bootstrap samples, columns are event days.
using Matrix = std::vector<Vector>;
// [Member 4 | Ruihao Wang] Addition, scaling, row centering and aggregation.
Vector& operator+=(Vector& left, const Vector& right);
Vector operator+(Vector left, const Vector& right);
Vector operator*(double factor, Vector values);
// Scale every row; subtract the same event-day vector from every row.
Matrix operator*(double factor, Matrix values);
Matrix operator-(Matrix values, const Vector& center);
Vector columnSum(const Matrix& values);
Vector square(Vector values);
} // namespace fre
