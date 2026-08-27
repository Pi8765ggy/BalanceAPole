#include "simulation.hpp"
#include <cmath>

void Simulation::reset(double angle) {
    state.cartPos = 0;
    state.cartV = 0;
    state.poleAngle = angle;
    state.poleAngleV = 0;
    state.simSeconds = 0;
}

void Simulation::update(float force, float dt) {
        float poleAngleSin = std::sin(state.poleAngle);
        float poleAngleCos = std::cos(state.poleAngle);

        float poleAngleA = ((GRAV_ACCEL * poleAngleSin) + poleAngleCos * 
                     ((-force - POLE_MASS * POLE_HALF_LEN * state.poleAngleV * state.poleAngleV * poleAngleSin) / 
                     (POLE_MASS + CART_MASS))) /
                     (POLE_HALF_LEN * (((float)4/3) - (POLE_MASS * poleAngleCos * poleAngleCos) / (POLE_MASS + CART_MASS)));

        float cartA = (force + POLE_MASS * POLE_HALF_LEN *
                (state.poleAngleV * state.poleAngleV * poleAngleSin - state.poleAngleV * poleAngleCos)) /
                (CART_MASS + POLE_MASS);

        state.poleAngleV += poleAngleA * dt;
        state.poleAngle += state.poleAngleV * dt;

        state.cartV += cartA * dt;
        state.cartPos += state.cartV * dt;

        state.simSeconds += dt;
}
