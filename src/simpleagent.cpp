#include "simpleagent.hpp"
#include "environment.hpp"
#include <random>
#include <iostream>

std::random_device SimpleAgent::rd;
std::mt19937 SimpleAgent::gen(SimpleAgent::rd());
std::uniform_real_distribution<double> SimpleAgent::dist(-10, 10);

Action SimpleAgent::decide(NormalizedState state) const {
    double score = state.poleAngle * w1 +
                   state.poleAngleV * w2 +
                   state.cartPos * w3 +
                   state.cartV * w4;
    if (score > 0) {
        return RIGHT;
    } else if (score < 0) {
        return LEFT;
    } else {
        return NONE;
    }
}

void SimpleAgent::randomize() {
    w1 = dist(gen);
    w2 = dist(gen);
    w3 = dist(gen);
    w4 = dist(gen);
}

void SimpleAgent::read_weights() {
    std::cout << "w1: " << w1 << " w2: " << w2 << " w3: " << w3 << " w4: " << w4 << std::endl;
}

void SimpleAgent::weight(double i1, double i2, double i3, double i4) {
    w1 = i1;
    w2 = i2;
    w3 = i3;
    w4 = i4;
}
