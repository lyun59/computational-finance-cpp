#include <iostream>
#include <iomanip>
#include "Function02.h"
#include "NonlinearSolver02.h"
int main()
{
    using namespace std;
    using namespace fre;

    double F=100.0;
    double T=3.0;
    double C=1.2;
    double P=98.56;
    double Acc=0.0001;
    double LEnd=0.0;
    double REnd=1.0;
    double Guess=0.02;

    NonlinearSolver solver(P, LEnd, REnd, Acc, Guess);
    CouponBond bond(F, T, C);
    cout << "Yield by bisection method: " << fixed << setprecision(4) << solver.SolveByBisect(&bond) << endl;
    cout << "Yield by Newton-Raphson method: " << fixed << setprecision(4) << solver.SolveByNR(&bond) << endl;
    return 0;
}
/*
Yield by bisection method: 0.0168
Yield by Newton-Raphson method: 0.0168
*/
