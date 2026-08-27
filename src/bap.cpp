#include <cstdlib>
#include <iostream>
#include <vector>
#include <algorithm>
#include "environment.hpp"
#include "simpleagent.hpp"
#include "simulation.hpp"
#define PI 3.1415926

int main(void) {

    std::cout << "Program initialized!\n" << "How many agents should be generated? (integer)\n";

    int size;
    std::cin >> size;

    std::cout << "Generating " << size << " agents...\n";
    std::vector<SimpleAgent> population;
    population.reserve(size);

    for (int i = 0; i < size; i++) {
        SimpleAgent ag;
        ag.randomize();
        population.push_back(ag);
    }

    std::cout << "Agents generated!\n" << "Starting simulation...\n\n";

    Environment env;
    int count = 0;

    double maxPoleAngle = 0;
    double maxPoleAngleV = 0;
    double maxCartPos = 0;
    double maxCartV = 0;

    for (SimpleAgent& agent : population) {
        int cycles = 0;
        int successes = 0;
        while (true) {
            NormalizedState state = env.resetSim();
            SimState simState;
            StepResult result;
            
            cycles++;

            while (!result.done) {
                result = env.step(agent.decide(state));
                state = result.normState;
                simState = result.physicsState;

                maxPoleAngle = std::max(maxPoleAngle, std::abs(simState.poleAngle));
                maxPoleAngleV = std::max(maxPoleAngleV, std::abs(simState.poleAngleV));
                maxCartPos = std::max(maxCartPos, std::abs(simState.cartPos));
                maxCartV = std::max(maxCartV, std::abs(simState.cartV));

                agent.fitness += result.reward;

                if (state.simSeconds >= 300) {
                    successes++;
                    break;
                }
            }

            if (successes < cycles) {
                break;
            }
            if (successes >= 100) {
                std::cout << "Agent #" << count << " has survived 100 cycles for five sim minutes per cycle.\n";
                agent.read_weights();
                std::cout << std::endl;
                break;
            }
        }
        count++;
    }

    std::cout << "Maximum values for sim state:"
              << "\nPole Angle (rads): " << maxPoleAngle
              << "\nPole Angle V: " << maxPoleAngleV
              << "\nCart Pos: " << maxCartPos
              << "\nCart V: " << maxCartV << std::endl;

    return 0;
}
