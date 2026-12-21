#include "Option08.h"
#include "BinomialTreeModel02.h"
#include "BinLattice02.h"
#include <iostream>
#include <cmath>
namespace fre {
    using namespace std;
    Option::~Option() {}
    double Call::Payoff(double z) const
    {
        if (z > K) return z - K;
        return 0.0;
    }
    double Put::Payoff(double z) const{
        if (z < K) return K - z;
        return 0.0;
    }
    double OptionCalculation::PriceByCRR(const BinomialTreeModel& Model)
    {
        double q = Model.RiskNeutProb();
        int N = pOption -> GetN();
        vector<double> Price(N+1);
        for(int i = 0; i <= N; i++)
        {
            Price[i] = pOption -> Payoff(Model.CalculateAssetPrice(N, i));
        }
        for(int n = N-1; n >= 0; n--)
        {
            for(int i = 0; i <= n; i++)
            {
                Price[i] = (q*Price[i+1] + (1-q)*Price[i])/Model.GetR();
            }
        }
        return Price[0];
    }
    double OptionCalculation::PriceByCRR(const BinomialTreeModel& Model, BinLattice<double>& PriceTree, BinLattice<double>& X, BinLattice<double>& Y)
    {
        double q = Model.RiskNeutProb();
        int N = pOption -> GetN();
        PriceTree.SetN(N);
        X.SetN(N);
        Y.SetN(N);
        vector<double> Price(N+1);
        for(int i = 0; i <= N; i++)
        {
            PriceTree.SetNode(N, i, pOption -> Payoff(Model.CalculateAssetPrice(N, i)));
        }
        for(int n = N-1; n >= 0; n--)
        {
            for(int i = 0; i <= n; i++)
            {
                PriceTree.SetNode(n, i, (q*PriceTree.GetNode(n+1, i+1) + (1-q)*PriceTree.GetNode(n+1, i))/Model.GetR());
                X.SetNode(n, i, (PriceTree.GetNode(n+1, i+1) - PriceTree.GetNode(n+1, i))/(Model.CalculateAssetPrice(n+1, i+1) - Model.CalculateAssetPrice(n+1, i)));
                Y.SetNode(n, i, (PriceTree.GetNode(n+1, i) - X.GetNode(n, i)*Model.CalculateAssetPrice(n+1, i))/Model.GetR());
            }
        }
        return PriceTree.GetNode(0, 0);
    }
    double OptionCalculation::PriceBySnell(const BinomialTreeModel& Model)
    {
        double q = Model.RiskNeutProb();
        int N = pOption -> GetN();
        BinLattice<double> PriceTree(N);
        BinLattice<bool> StoppingTree(N);
        double ContVal = 0;
        double ExerciseVal = 0;
        for(int i = 0; i <= N; i++)
        {
            PriceTree.SetNode(N, i, pOption -> Payoff(Model.CalculateAssetPrice(N, i)));
            StoppingTree.SetNode(N, i, 1);
        }
        for(int n = N - 1; n >= 0; n--)
        {
            for(int i = 0; i <= n; i++)
            {
                ContVal = (q * PriceTree.GetNode(n + 1, i + 1) + (1 - q)*PriceTree.GetNode(n+1, i))/Model.GetR();
                ExerciseVal = pOption->Payoff(Model.CalculateAssetPrice(n, i));
                PriceTree.SetNode(n, i, ExerciseVal);
                StoppingTree.SetNode(n, i, (ExerciseVal > 0.0));
                if (ContVal > PriceTree.GetNode(n, i))
                {
                    PriceTree.SetNode(n, i, ContVal);
                    StoppingTree.SetNode(n, i, 0);
                }
            }
        }
        return PriceTree.GetNode(0,0);
    }
    double OptionCalculation::PriceBySnell(const BinomialTreeModel& Model, BinLattice<double>& PriceTree, BinLattice<bool>& StoppingTree)
    {
        double q = Model.RiskNeutProb();
        int N = pOption -> GetN();
        PriceTree.SetN(N);
        StoppingTree.SetN(N);
        double ContVal = 0;
        double ExerciseVal = 0;
        for(int i = 0; i <= N; i++)
        {
            PriceTree.SetNode(N, i, pOption -> Payoff(Model.CalculateAssetPrice(N, i)));
            StoppingTree.SetNode(N, i, 1);
        }
        for(int n = N - 1; n >= 0; n--)
        {
            for(int i = 0; i <= n; i++)
            {
                ContVal = (q * PriceTree.GetNode(n + 1, i + 1) + (1 - q)*PriceTree.GetNode(n+1, i))/Model.GetR();
                ExerciseVal = pOption->Payoff(Model.CalculateAssetPrice(n, i));
                PriceTree.SetNode(n, i, ExerciseVal);
                StoppingTree.SetNode(n, i, (ExerciseVal > 0.0));
                if (ContVal > PriceTree.GetNode(n, i))
                {
                    PriceTree.SetNode(n, i, ContVal);
                    StoppingTree.SetNode(n, i, 0);
                }
            }
        }
        return PriceTree.GetNode(0,0);
    }
}
