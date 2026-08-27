#pragma once

#include "environment.hpp"
#include <random>

class SimpleAgent {
    private:
        static std::random_device rd;
        static std::mt19937 gen;
        static std::uniform_real_distribution<double> dist;
        double w1, w2, w3, w4;
    public:
        double fitness;
        int cycles;
        SimpleAgent mutate();
        void weight(double, double, double, double);
        Action decide(SimState) const;
        void randomize();
        void read_weights();
};
