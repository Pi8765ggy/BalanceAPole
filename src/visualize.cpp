#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <iostream>
#include <algorithm>
#include "environment.hpp"
#include "simpleagent.hpp"
#include "simulation.hpp"

#define PI 3.1415926

// Window size in px, width and height
int main() {

    Environment env;
    SimpleAgent agent;

    double w1, w2, w3, w4;
    std::cout << "Enter weights for agent:\n";
    std::cout << "w1: ";
    std::cin >> w1;
    std::cout << "w2: ";
    std::cin >> w2;
    std::cout << "w3: ";
    std::cin >> w3;
    std::cout << "w4: ";
    std::cin >> w4;

    agent.weight(w1, w2, w3, w4);
    NormalizedState state = env.resetSim();

    // Create Window
    sf::VideoMode desktopMode = sf::VideoMode::getDesktopMode();
    sf::RenderWindow window(desktopMode, "BAP", sf::Style::None, sf::State::Fullscreen);

    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;

    sf::Vector2u size = window.getSize();
    auto [WinWidth, WinHeight] = size;

    sf::Clock clock;

    // Define pole parameters and set pole properties
    const sf::Texture texture("Pole.png");
    const short int poleRad = 100;
    sf::CircleShape pole(poleRad);

    pole.setTexture(&texture);
    pole.setOutlineThickness(5.f);
    pole.setOutlineColor(sf::Color::White);
    pole.setOrigin({poleRad, poleRad});
    pole.setPosition({(float)WinWidth / 2, (float)WinHeight / 2});
    pole.setScale({2, 2});

    // Define cart parameters and properties
    const short int cartWidth = 200;
    const short int cartHeight = 100;
    sf::RectangleShape cart({cartWidth, cartHeight});

    cart.setOrigin({(float)cartWidth / 2, 0});
    cart.setPosition({(float)WinWidth / 2, (float)WinHeight / 2});

    //----------- Main Game Loop ----------//
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }

            if (event->is<sf::Event::KeyPressed>()) {
                state = env.resetSim();
            }
        }

        float dt = std::min((double)clock.restart().asSeconds(), (double)0.33);

        env.deltatime(dt);
        StepResult result = env.step(agent.decide(state));
        SimState simstate = result.physicsState;
        state = result.normState;

        if (result.done) {
            state = env.resetSim();
        }

        pole.setRotation(sf::degrees(simstate.poleAngle / PI * 180));
        cart.setPosition({(float)WinWidth / 2 + (float)simstate.cartPos * 30, cart.getPosition().y});
        pole.setPosition(cart.getPosition());

        window.clear();
        window.draw(pole);
        window.draw(cart);
        window.display();
    }
}
