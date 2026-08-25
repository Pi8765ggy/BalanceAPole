#include <SFML/Graphics.hpp>
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Text.hpp>
#include <SFML/System/Angle.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Keyboard.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <algorithm>
#include <cmath>

#define PI 3.1415926

// Window size in px, width and height
int main() {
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

    // Physics parameters (all in SI units)
    const float cartMass = 2;
    const float poleMass = 0.3;
    const float poleLength = 2;
    const float poleHalfLength = poleLength / 2;
    const float gravAccel = 9.81;
    const float cartForce = 15;

    float poleAngle = 0;
    float poleAngleV = 0;
    float poleAngleA = 0;

    float poleAngleSin, poleAngleCos;

    float cartPos = 0;
    float cartV = 0;
    float cartA = 0;

    int playerForce = 0;

    //----------- Main Game Loop ----------//
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        float dt = std::min((double)clock.restart().asSeconds(), (double)0.33);

        poleAngleSin = std::sin(poleAngle);
        poleAngleCos = std::cos(poleAngle);

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) {
            playerForce = 20;
        } else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) {
            playerForce = -20;
        } else {
            playerForce = 0;
        }

        // Physics calculations
        poleAngleA = ((gravAccel * poleAngleSin) + poleAngleCos * 
                     ((-playerForce - poleMass * poleHalfLength * poleAngleV * poleAngleV * poleAngleSin) / (poleMass + cartMass))) /
                     (poleHalfLength * (((float)4/3) - (poleMass * poleAngleCos * poleAngleCos) / (poleMass + cartMass)));

        cartA = (playerForce + poleMass * poleHalfLength * (poleAngleV * poleAngleV * poleAngleSin - poleAngleV * poleAngleCos)) /
                (cartMass + poleMass);


        poleAngleV += poleAngleA * dt;
        cartV += cartA * dt;

        poleAngle += poleAngleV * dt;
        cartPos += cartV * dt;

        pole.setRotation(sf::degrees(poleAngle / PI * 180));
        cart.setPosition({(float)WinWidth / 2 + cartPos * 20, cart.getPosition().y});
        pole.setPosition(cart.getPosition());

        window.clear();
        window.draw(pole);
        window.draw(cart);
        window.display();
    }
}
