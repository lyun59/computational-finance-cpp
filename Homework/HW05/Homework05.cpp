#include "BinomialTreeModel02.h"
#include "Option05.h"
#include "DoubleDigitOption.h"
#include "SpreadOptions.h"
#include <iostream>
#include <iomanip>
int main()
{
    using namespace std;
    using namespace fre;
    int N = 8;
    double U = 1.15125, D = 0.86862, R = 1.00545;
    double S0 = 106.00;
    double K1 = 100, K2 = 110;
    BinomialTreeModel binModel(S0, U, D, R);
    DoubleDigitOption digit(N, K1, K2);
    Strangle strangle(N, K1, K2);
    Butterfly butterfly(N, K1, K2);
    OptionCalculation optionCalculation(&digit);
    try{
        binModel.ValidateInputData();
        cout << "European double digit option price = " << fixed << setprecision(2) << optionCalculation.PriceByCRR(binModel) << endl;
        optionCalculation.UpdateOption(&strangle);
        cout << "European strangle option price = " << fixed << setprecision(2) << optionCalculation.PriceByCRR(binModel) << endl;
        optionCalculation.UpdateOption(&butterfly);
        cout << "European butterfly option price = " << fixed << setprecision(2) << optionCalculation.PriceByCRR(binModel) << endl;
    }catch (const exception & e){
        cerr << "Exception: " << e.what() << endl;
        return -1;
    }catch(...){
        cerr << "Unknown error occurred." << endl;
        return -1;
    }
    return 0;
}

/*
Input data checked
There is no arbitrage

European double digit option price = 0.26
European strangle option price = 28.39
European butterfly option price = 1.04
*/
