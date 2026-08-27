#include "environment.hpp"

#define PI 3.1415926

StepResult Environment::step(Action ac) {
    int force = MAX_FORCE * ac;
    sim.update(force, dt);

    SimState newState = sim.getState();
    double reward;
    bool done;
    if (newState.poleAngle > PI || newState.poleAngle < -PI) {
        // Pole fell
        reward = -1;
        done = true;
    } else {
        // Pole is still upright
        reward = 1;
        done = false;
    }

    return {
        newState,
        reward,
        done
    };
}

SimState Environment::resetSim() {
    double randomAngle = angleDist(gen);
    sim.reset(randomAngle);
    return sim.getState();
}
