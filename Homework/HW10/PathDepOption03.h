#pragma once
#include "MCModel.h"

namespace fre {
    class PathDepOption
    {
    protected:
        double Price, PricingError, delta, gamma;
        double K;
        double T;
        int m;
    public:
        PathDepOption(double K_, double T_, int m_) :Price(0.0), PricingError(0.0), delta(0.0), gamma(0.0), K(K_), T(T_), m(m_)
        {}
        virtual ~PathDepOption() {}
        virtual double Payoff(const SamplePath& S) const = 0;
        double PriceByMC(const MCModel& Model, long N, double epsilon);
        double GetT() { return T; }
        double GetPrice() { return Price; }
        double GetPricingError() { return PricingError; }
        double GetDelta() { return delta; }
        double GetGamma() { return gamma; }
    };

    class ArthmAsianCall : public PathDepOption
    {
    public:
        ArthmAsianCall(double K_, double T_, int m_) :PathDepOption(K_, T_, m_) {}
        double Payoff(const SamplePath& S) const;
    };
}
