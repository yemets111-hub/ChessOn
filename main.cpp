#include <SFML/Graphics.hpp>
#include "Game.h"

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800, 800 }),
        "Chess"
    );

    Game game;

    float tileSize = 100.f;

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    game.handleInput(
                        mouse->position,
                        tileSize
                    );
                }
            }
        }

        game.updateNetwork();

        window.clear();
        game.render(window, tileSize);
        window.display();
    }

    return 0;
}