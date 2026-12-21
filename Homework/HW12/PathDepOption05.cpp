#include "PathDepOption05.h"
#include <cmath>

namespace fre {
    void Rescale(SamplePath&S, double x, int k)
    {
        int m = S.size();
        for (int j = 0; j < m; j++) S[j][k] = x*S[j][k];
    }

    double PathDepOption::PriceByMC(MCModel& Model, long N, double epsilon)
    {
        double H = 0.0;
        SamplePath S(m);

        Vector S0 = Model.GetS0();
        int d = Model.GetS0().size();
        delta.assign(d, 0.0);

        for (long i = 0; i < N; i++)
        {
            Model.GenerateSamplePath(T, m, S);
            double payoff = Payoff(S);
            H = (i*H + payoff)/(i+1.0);
            for(int j = 0; j < d; j++)
            {
                SamplePath S1 = S;
                Rescale(S1, 1.0 + epsilon, j);
                delta[j] = (i*delta[j] + (Payoff(S1) - payoff)/(epsilon*S0[j]))/(i+1.0);
            }
        }
        double discount = std::exp(-Model.GetR() * T);
        Price = discount * H;
        for(int j = 0; j < d; j++)
        {
            delta[j] *= discount;
        }

        return Price;
    }

    double ArthmAsianCall::Payoff(const SamplePath& S) const
    {
        double Ave = 0.0;
        int d = S[0].size();
        Vector one(d);
        for (int i = 0; i < d; i++) one[i] = 1.0;
        for (int k = 0; k < m; k++)
        {
            Ave = (k * Ave + (one ^ S[k])) / (k + 1.0);
        }
        if (Ave < K) return 0.0;
        return Ave - K;
    }
}
