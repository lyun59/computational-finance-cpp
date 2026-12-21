#pragma once
namespace fre {
    class Function
    {
        public:
        virtual double Value(double Y) = 0;
        virtual double Deriv(double Y) = 0;
        virtual ~Function() {}
    };
}
