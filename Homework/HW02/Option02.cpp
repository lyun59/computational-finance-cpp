#include "Option02.h"
#include "BinomialTreeModel.h"
#include <iostream>
#include <cmath>

namespace fre {
    int GetInputData(int& N, double& K)
    {
        std::cout << "Enter steps to expiry N: "; std::cin >> N;
        std::cout << "Enter strike price K: "; std::cin >> K;
        std::cout << std::endl;
        return 0;
    }

    double *PriceByCRR(double S0, double U, double D, double R, int N, double K, double (*Payoff)(double z, double K))
    {
        double q = RiskNeutProb(U, D, R);
        double *Price = new double[N+1];

        for (int i = 0; i <= N; i++)
        {
            Price[i] = Payoff(CalculateAssetPrice(S0, U, D, N, i), K);
        }
        for (int n = N-1; n>=0; --n)
        {
            for (int i = 0; i<=n; ++i)
            {
                Price[i] = (q * Price[i + 1] + (1 - q) * Price[i])/R;
            }
        }

        return Price;
    }

    double CallPayoff(double z, double K)
    {
        if (z > K) return z - K;
        return 0.0;
    }

    double PutPayoff(double z, double K)
    {
        return (z < K) ? (K - z) : 0.0;
    }

    double DigitCallPayoff(double z, double K)
    {
        if (z>K) return 1.0;
        return 0.0;
    }

    double DigitPutPayoff(double z, double K)
    {
        if (z<K) return 1.0;
        return 0.0;
    }
}
