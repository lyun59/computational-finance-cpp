#pragma once
#include "PathDepOption04.h"
namespace fre {

    class GmtrAsianCall : public PathDepOption
    {
    public:
        GmtrAsianCall(double K_, double T_, int m_) : PathDepOption(K_, T_, m_) {}
        double Payoff(const SamplePath& S) const;
        double PriceByBSFormula(const MCModel& Model);
        double DeltaByBSFormula(const MCModel& Model);
    };
}
