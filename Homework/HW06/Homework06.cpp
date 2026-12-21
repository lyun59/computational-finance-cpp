#include "BinomialTreeModel02.h"
#include "Option08.h"
#include <iostream>
#include <iomanip>
int main()
{
    using namespace std;
    using namespace fre;
    int N = 8;
    double U = 1.15125, D = 0.86862, R = 1.00545;
    double S0 = 106.0, K = 100.0;
    BinomialTreeModel binModel(S0, U, D, R);
    Call call(N, K);
    Put put(N, K);
    BinLattice<double> PriceTree, X, Y;
    BinLattice<bool> StoppingTree;
    try{
        binModel.ValidateInputData();
        OptionCalculation optionCalculation(&call);
        cout << "European call prices by PriceByCRR = " << fixed << setprecision(3) << optionCalculation.PriceByCRR(binModel) << endl << endl;
        cout << "European call by HW6 PriceByCRR = " << fixed << setprecision(3) << optionCalculation.PriceByCRR(binModel, PriceTree, X, Y) << endl <<endl;
        cout << "Stock positions in replicating strategy:" << endl << endl;
        X.Display();
        cout << "Money market account positions in replicating strategy:" << endl << endl;
        Y.Display();
        optionCalculation.UpdateOption(&put);
        cout << "European put prices by PriceByCRR = " << fixed << setprecision(3) << optionCalculation.PriceByCRR(binModel) << endl << endl;
        cout << "European put prices by HW6 PriceByCRR = " << fixed << setprecision(3) << optionCalculation.PriceByCRR(binModel, PriceTree, X, Y) << endl<< endl;
        cout << "Stock positions in replicating strategy:" << endl << endl;
        X.Display();
        cout << "Money market account positions in replicating strategy:" << endl << endl;
        Y.Display();
    }catch (const exception& e){
        cout << "Exception: " << e.what() << endl;
        return -1;
    }catch (...){
        cout << "Unknown error occurred." << endl;
        return -1;
    }
    return 0;
}
