#pragma once

#include "environment.hpp"

class SimpleAgent {
    private:
        double w1, w2, w3, w4;
    public:
        double fitness;
        SimpleAgent mutate();
        void weight(double, double, double, double);
        Action decide(SimState);
};
