#include <iostream>
#include <vector>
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

    for (SimpleAgent& agent : population) {
        int cycles = 0;
        int successes = 0;
        while (true) {
            SimState state = env.resetSim();
            StepResult result;
            
            cycles++;

            while (!result.done) {
                result = env.step(agent.decide(state));
                state = result.state;
                agent.fitness += result.reward;

                if (state.simSeconds >= 3600) {
                    successes++;
                    break;
                }
            }

            if (successes < cycles) {
                break;
            }
            if (successes >= 100) {
                std::cout << "Agent #" << count << " has survived 100 cycles for an hour each.\n";
                agent.read_weights();
                std::cout << std::endl;
                break;
            }
        }
        count++;
    }

    return 0;
}
