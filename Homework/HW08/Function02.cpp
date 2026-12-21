#include "Function02.h"
#include <cmath>
using namespace std;
namespace fre{
    double CouponBond::Value(double Y)
    {
        double p = 0.0;
        for(int n = 1; n <= T; n++)
        {
            p += C*exp(-Y*n);
        }
        p += F*exp(-Y*T);
        return p;
    }
    double CouponBond::Deriv(double Y)
    {
        double derivative = 0.0;
        for(int n = 1; n <= T; n++)
        {
            derivative += -n*C*exp(-Y*n);
        }
        derivative += -T*F*exp(-Y*T);
        return derivative;
    }
}
