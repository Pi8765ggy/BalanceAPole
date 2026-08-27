#include <iostream>
#include "environment.hpp"
#define PI 3.1415926

int main(void) {
    
    Environment env;
    StepResult result;


    for (int i = 0; i < 1000; i++) {

        result.state = env.resetSim();
        result.done = false;

        std::cout << "Trial #: " << i << std::endl;
        std::cout << "Pole started at angle: " << result.state.poleAngle << " degrees.\n";

        while (!(result.done)) {
            result = env.step(NONE);
        }

        std::cout << "Ended after " << result.state.simSeconds << " simulated seconds.\n";
        std::cout << std::endl;

    }

    return 0;
}
