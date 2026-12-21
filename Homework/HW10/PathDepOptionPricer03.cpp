#include <iostream>
#include "PathDepOption03.h"

int main()
{
    using namespace std;
    using namespace fre;

    double S0 = 100.0, r = 0.03, sigma = 0.2;
    MCModel model(S0, r, sigma);

    double K = 100.0, T = 1.0 / 12.0;
    int m = 30;

    ArthmAsianCall option(K, T, m);

    long N = 30000;
    double epsilon = 0.001;
    option.PriceByMC(model, N, epsilon);
    cout << "Arithmetic Asian Call by direct Monte Carlo = " << option.GetPrice() << endl
        << "Error = " << option.GetPricingError() << endl
        << "delta = " << option.GetDelta() << endl
        << "gamma = " << option.GetGamma() << endl;

    return 0;
}
/*
Arithmetic Asian Call by direct Monte Carlo = 1.42078
Error = 0.0120371
delta = 0.524133
gamma = 0.11721
*/
