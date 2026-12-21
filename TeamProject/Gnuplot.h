#pragma once
#include "Matrix.h"
#include <cstdio>

namespace fre {
// [Member 5 | Yifan Song] Manage the chart lifetime and own the three CAAR series.
class Gnuplot {
public:
    Gnuplot(const Vector& days, const Matrix& curves);
    ~Gnuplot();
    Gnuplot(const Gnuplot&) = delete;
    Gnuplot& operator=(const Gnuplot&) = delete;
    void plot();
private:
    Vector days;
    Matrix curves;
    FILE* pipe = nullptr;
};
} // namespace fre
