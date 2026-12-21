#pragma once
#include "Option05.h"

namespace fre {

    class DoubleDigitOption : public EurOption
    {
        private:
        double K1, K2;

        public:
        DoubleDigitOption(int N_, double K1_, double K2_): EurOption(N_), K1(K1_), K2(K2_) {};
        ~DoubleDigitOption() {}
        double Payoff(double z) const;
    };

}
