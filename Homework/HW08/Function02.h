#pragma once
#include "Function.h"
namespace fre{
    class CouponBond: public Function
    {
        private:
        double F, T, C;
        public:
        CouponBond(double F_, double T_, double C_):F(F_), T(T_), C(C_){}
        double Value(double Y);
        double Deriv(double Y);
    };
}
