#include "Gnuplot.h"
#include <cstdlib>
#include <stdexcept>

using namespace std;

namespace fre {

// [Course] The gnuplot example supplies the command and data pipe pattern.
// [Member 5 | Yifan Song] Validate the display and the three aligned CAAR curves.
Gnuplot::Gnuplot(const Vector& days_, const Matrix& curves_) : days(days_), curves(curves_) {
    const char* display = getenv("DISPLAY");
    if (!display || !*display) throw runtime_error("X11 display unavailable.");
    if (days.empty() || curves.size() != 3) throw invalid_argument("Invalid plot data.");
    for (const auto& curve : curves)
        if (curve.size() != days.size()) throw invalid_argument("Plot sizes differ.");
    pipe = popen("gnuplot -persist", "w");
    if (!pipe) throw runtime_error("Cannot open gnuplot.");
}

Gnuplot::~Gnuplot() { if (pipe) pclose(pipe); }

// [Member 5 | Yifan Song] Draw the event-day reference and group legend on one X11 chart.
void Gnuplot::plot() {
    if (!pipe) throw runtime_error("Plot pipe already closed.");
    fprintf(pipe, "set terminal x11\nset grid\nset xlabel 'Event day'\n"
                  "set ylabel 'Expected CAAR (%%)'\n"
                  "set arrow from 0, graph 0 to 0, graph 1 nohead dt 2\n"
                  "plot '-' with lines title 'Beat', '-' with lines title 'Meet', "
                  "'-' with lines title 'Miss'\n");
    for (const auto& curve : curves) {
        for (size_t i = 0; i < days.size(); ++i)
            fprintf(pipe, "%.0f %.12g\n", days[i], curve[i]);
        fprintf(pipe, "e\n");
    }
    const bool written = fflush(pipe) == 0;
    const int status = pclose(pipe);
    pipe = nullptr;
    if (status != 0 || !written) throw runtime_error("gnuplot could not display the chart.");
}

} // namespace fre
