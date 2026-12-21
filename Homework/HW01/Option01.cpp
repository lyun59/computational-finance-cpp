#include "Option01.h"
#include "BinomialTreeModel.h"
#include <iostream>
#include <cmath>

namespace fre {
    double Factorial(const int n)
    {
        double result = 1.0;

        for (int j = 1; j <= n; j++)
        {
            result = result * j;
        }

        return result;
    }

    double PriceByCRR(double S0, double U, double D, double R, const int N, double K)
    {
        double q = RiskNeutProb(U, D, R);
        double Price = 0.0;

        for (int i = 0; i <= N; i++)
        {
            double binomialCoefficient = Factorial(N) / (Factorial(i) * Factorial(N-i));

            double probability = pow(q, i) * pow(1-q, N-i);

            double payoff = CallPayoff(CalculateAssetPrice(S0, U, D, N, i), K);

            Price = Price + binomialCoefficient * probability * payoff;
        }

        return Price / pow(R, N);
    }

    double CallPayoff(double z, double K)
    {
        if (z > K) return z - K;
        return 0.0;
    }
}
/*
European call option price = 21.68
*/
