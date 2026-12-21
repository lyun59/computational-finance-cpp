#include "Option05.h"
#include <iostream>

int main() {
    const fre::BullSpread bull(8, 100, 110);
    const fre::BearSpread bear(8, 100, 110);
    for (double spot : {90., 100., 102., 105., 108., 110., 120.}) {
        if (bull.Payoff(spot) + bear.Payoff(spot) != 10 ||
            bull.Payoff(spot) != fre::Call(8, 100).Payoff(spot) - fre::Call(8, 110).Payoff(spot)) {
            std::cerr << "Spread identity failed at " << spot << '\n';
            return 1;
        }
    }
}
