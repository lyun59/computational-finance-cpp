#include "DoubleDigitOption.h"
#include "SpreadOptions.h"
#include <iostream>

int main() {
    const fre::DoubleDigitOption digital(8, 100, 110);
    const fre::Strangle strangle(8, 100, 110);
    const fre::Butterfly butterfly(8, 100, 110);
    struct Case { double spot, digital, strangle, butterfly; };
    const Case cases[] = {
        {90, 0, 10, 0}, {100, 0, 0, 0}, {102, 1, 0, 2}, {105, 1, 0, 5},
        {108, 1, 0, 2}, {110, 0, 0, 0}, {120, 0, 10, 0}
    };
    for (const auto& c : cases) {
        if (digital.Payoff(c.spot) != c.digital || strangle.Payoff(c.spot) != c.strangle ||
            butterfly.Payoff(c.spot) != c.butterfly) {
            std::cerr << "Payoff mismatch at " << c.spot << '\n';
            return 1;
        }
    }
}
