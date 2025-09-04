#include <SFML/Graphics.hpp>
#include <SFML/System.hpp>
#include <ctime>
#include <cmath>

int main() {
    sf::RenderWindow window(sf::VideoMode(400, 400), "Analog Clock");
    window.setFramerateLimit(60);

    sf::CircleShape clockFace(180);
    clockFace.setFillColor(sf::Color::White);
    clockFace.setOutlineThickness(5);
    clockFace.setOutlineColor(sf::Color::Black);
    clockFace.setOrigin(180, 180);
    clockFace.setPosition(200, 200);

    sf::RectangleShape hourHand(sf::Vector2f(90, 5));
    hourHand.setFillColor(sf::Color::Black);
    hourHand.setOrigin(0, 2.5);

    sf::RectangleShape minuteHand(sf::Vector2f(140, 3));
    minuteHand.setFillColor(sf::Color::Blue);
    minuteHand.setOrigin(0, 1.5);

    sf::RectangleShape secondHand(sf::Vector2f(160, 2));
    secondHand.setFillColor(sf::Color::Red);
    secondHand.setOrigin(0, 1);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event))
            if (event.type == sf::Event::Closed) window.close();

        time_t now = time(0);
        tm *ltm = localtime(&now);

        float seconds = ltm->tm_sec;
        float minutes = ltm->tm_min + seconds/60.0;
        float hours = ltm->tm_hour%12 + minutes/60.0;

        secondHand.setRotation(seconds*6); // 360/60
        minuteHand.setRotation(minutes*6);
        hourHand.setRotation(hours*30); // 360/12

        secondHand.setPosition(200,200);
        minuteHand.setPosition(200,200);
        hourHand.setPosition(200,200);

        window.clear(sf::Color::White);
        window.draw(clockFace);
        window.draw(hourHand);
        window.draw(minuteHand);
        window.draw(secondHand);
        window.display();
    }
}
