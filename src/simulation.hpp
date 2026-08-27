#pragma once

typedef struct simulation_state {
    double poleAngle = 0;
    double poleAngleV = 0;
    double cartPos = 0;
    double cartV = 0;
    double simSeconds = 0;
} SimState;

class Simulation {
    private:
        SimState state;
        // Physics parameters (all in SI units)
        static constexpr double CART_MASS = 2;
        static constexpr double POLE_MASS = 0.3;
        static constexpr double POLE_LEN = 2;
        static constexpr double POLE_HALF_LEN = POLE_LEN / 2;
        static constexpr double GRAV_ACCEL = 9.81;
    public:
        void reset(double angle);
        void update(float force, float dt);
        const SimState& getState() const { return state; };
};
