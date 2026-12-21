#include <iostream>
#include "DefInt.h"
#include <stdexcept>
using namespace std;

// Constructor Definition
DefInt::DefInt(double a, double b, double (*f)(double)): a(a), b(b), pFunc(f)
{
}
// ByTrapzoid() Definition
double DefInt::ByTrapzoid(int N)
{
    double h = (b - a)/N;
    double total = 0.0;
    for (int k = 1; k <= N; k++)
    {
        double xLeft = a + (k - 1) * h;
        double xRight = a + k * h;
        double trapArea = (h/2)*(pFunc(xLeft) + pFunc(xRight));

        total += trapArea;
    }

    return total;
}

// BySimpson() Definition
double DefInt::BySimpson(int N)
{
    if (N <= 0 || N %2 != 0)
    {
        throw std::invalid_argument("N must be a positive even integer");
    }
    double h = (b - a)/N;
    double total = pFunc(a) + pFunc(b);
    for (int k = 1; k < N; k++)
    {
        double x = a + k * h;
        if (k % 2 == 1)
        {
            total += 4 * pFunc(x);
        }
        else
        {
            total += 2 * pFunc(x);
        }
    }

    return (h/3) * total;
}
