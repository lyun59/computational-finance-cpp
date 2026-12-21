#pragma once

namespace fre {
	//pricing European option
	double PriceByCRR(double S0, double U, double D, double R, const int N, double K);

	//computing factorial
	double Factorial(const int n);

	//computing call payoff
	double CallPayoff(double z, double K);
}
