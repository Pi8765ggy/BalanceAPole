#include "environment.hpp"
#include "simulation.hpp"
#include <algorithm>

#define PI 3.1415926

NormalizedState normalize(SimState physstate) {
    double nPoleAngle = std::clamp((physstate.poleAngle / PI), -1.0, 1.0);
    double nPoleV = std::clamp((physstate.poleAngleV / 7.5), -1.0, 1.0);
    double nCartPos = std::clamp((physstate.cartPos / 20), -1.0, 1.0);
    double nCartV = std::clamp((physstate.cartV / 10), -1.0, 1.0);

    return {
        nPoleAngle,
        nPoleV,
        nCartPos,
        nCartV,
        physstate.simSeconds
    };
}

StepResult Environment::step(Action ac) {
    int force = MAX_FORCE * ac;
    sim.update(force, dt);

    SimState physstate = sim.getState();
    double reward;
    bool done;
    if (physstate.poleAngle > PI || physstate.poleAngle < -PI || std::abs(physstate.cartPos) > 20) {
        // Pole fell
        reward = -1;
        done = true;
    } else {
        // Pole is still upright
        reward = 1;
        done = false;
    }

    NormalizedState normstate = normalize(physstate);

    return {
        physstate,
        normstate,
        reward,
        done
    };
}

NormalizedState Environment::resetSim() {
    double randomAngle = angleDist(gen);
    sim.reset(randomAngle);
    return normalize(sim.getState());
}

void Environment::deltatime(float f) {
    dt = f;
}
