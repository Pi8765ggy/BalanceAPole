#pragma once

#include "simulation.hpp"
#include <random>

typedef enum action {
    LEFT = -1,
    NONE = 0,
    RIGHT = 1
} Action;

typedef struct normalizedstate {
    double poleAngle;
    double poleAngleV;
    double cartPos;
    double cartV;
    double simSeconds;
} NormalizedState;

typedef struct stepresult {
    SimState physicsState;
    NormalizedState normState;
    double reward;
    bool done = false;
} StepResult;

class Environment {
    private:
        std::random_device rd;
        std::mt19937 gen{rd()};
        std::uniform_real_distribution<double> angleDist{-0.4, 0.4};

        float dt = (float) 1 / 60;
        static constexpr int MAX_FORCE = 15;

        Simulation sim;

    public:
        StepResult step(Action);
        NormalizedState resetSim();
        void deltatime(float);
};
