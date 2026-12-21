#pragma once
class DefInt{
    private:
    double a;
    double b;
    double (*pFunc)(double);

    public:
    DefInt(double a, double b, double (*f)(double));
    double ByTrapzoid(int N);
    double BySimpson(int N);
};
