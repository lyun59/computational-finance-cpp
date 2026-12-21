#include "BinomialTreeModel02.h"
#include "Option08.h"
#include <iostream>
#include <iomanip>
#include <cmath>
int main()
{
    using namespace std;
    using namespace fre;
    int N = 8;
    double S0 = 106.0, K = 100.0;
    double r=0.058;
    double sigma=0.46;
    double T=(double)9/12;
    double U = exp(sigma * sqrt(T/N));
    double D = 1.0/double (U);
    double R = exp(r * T/N);
    cout << setiosflags(ios::fixed) << setprecision(5);
    cout << "S0 = " << S0 << endl;
    cout << "r = " << r << endl;
    cout << "sigma = " << sigma << endl;
    cout << "T = " << T << endl;
    cout << "K = " << K << endl;
    cout << "N = " << N << endl << endl <<endl;
    cout << "U = " << U << endl;
    cout << "D = " << D << endl;
    cout << "R = " << R << endl << endl << endl;

    BinomialTreeModel binModel(S0, U, D, R);
    Call call(N, K);
    try{
        binModel.ValidateInputData();
        OptionCalculation optionCalculation(&call);
        cout << "American call option price = " << fixed << setprecision(3) << optionCalculation.PriceBySnell(binModel) << endl << endl;
    }catch (const exception& e){
        cout << "Exception: " << e.what() << endl;
        return -1;
    }catch (...){
        cout << "Unknown error occurred." << endl;
        return -1;
    }
    return 0;
}
/*
S0 = 106.00000
r = 0.05800
sigma = 0.46000
T = 0.75000
K = 100.00000
N = 8


U = 1.15125
D = 0.86862
R = 1.00545


Input data checked
There is no arbitrage

American call option price = 21.682
*/
