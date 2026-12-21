#include <iostream>
#include "DefInt.h"
using namespace std;
// f(double x)
double f(double x)
{
    return x*x*x - x*x + 1;
}

int main()
{
    DefInt MyInt(1.0, 2.0, f);
    double result = MyInt.ByTrapzoid(1000);
    double simpsonResult = MyInt.BySimpson(1000);
    cout << result << endl;
    cout << simpsonResult << endl;
    return 0;
}


/*
Test Function: f(x) = x*x*x - x*x + 1
Integration Interval: [1.0, 2.0]

Exact Integral: 29/12 = 2.41666667

Trapezoidal Rule Results:
N = 100:  2.41673
N = 1000: 2.41667

Simpson's Rule Results:
N = 1000: 2.41667
*/
