// TestEuropeanOption.cpp
// Test program for the exact solutions of European options.
// (C) Datasim Component Technology BV 2003-2006
//

#include "EuropeanOption.hpp"
#include <iostream>
#include <cmath>

int main()
{
	// Q1: Call option on a stock
	EuropeanOption callOption;
	const char* optionName = (callOption.GetOptType()[0] == 'C') ? "Call" : "Put";
	cout << "Q1: " << optionName << " option on a stock: " << callOption.Price() << endl;

	// Q2: Put option on a non-dividend-paying stock
    EuropeanOption putOption(
        "P",
        50.0,
        50.0,
        3.0 / 12.0,
        0.10,
        0.30,
        0.10
    );

    const char* q2OptionName =
        (putOption.GetOptType()[0] == 'C') ? "Call" : "Put";

    cout << "Q2: " << q2OptionName
         << " option on a stock: "
         << putOption.Price() << endl;

	// Q3: Put option with a cash dividend
	double dividend = 1.50;
	double dividendTime = 2.0 / 12.0;
	double interestRate = 0.10;

	double dividendPV = dividend * exp(-interestRate * dividendTime);
	double adjustedStockPrice = 50.0 - dividendPV;
	EuropeanOption dividendPutOption(
		"P",
		adjustedStockPrice,
		50.0,
		3.0 / 12.0,
		0.10,
		0.30,
		0.10
	);

	const char* q3OptionName =
		dividendPutOption.GetOptType()[0] == 'C' ? "Call" : "Put";

	cout << "Q3: " << q3OptionName
		<< " option with dividend: "
		<< dividendPutOption.Price() << endl;

	return 0;
}

/*
Q1: Call option on a stock: 2.13293
Q2: Put option on a stock: 2.37561
Q3: Put option with dividend: 3.03039
*/
