#include <iostream>
#include <optional>
#include <SFML/Graphics.hpp>
#include "Game.h"

int main()
{
label:
    sf::RenderWindow window(sf::VideoMode({1100u, 800u}), "The Chess",
                            sf::Style::Titlebar | sf::Style::Close);
    Game chess(sf::Color(0xf3bc7aff), sf::Color(0xae722bff));
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (const auto *mousePressed = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mousePressed->button == sf::Mouse::Button::Left)
                {
                    const int mx = mousePressed->position.x;
                    const int my = mousePressed->position.y;
                    if (mx >= 0 && mx <= 800 && my >= 0 && my <= 800)
                    {
                        int x = my / 100, y = mx / 100;
                        if (!chess.getSelected() && chess.isOver == false)
                        {
                            chess.SelectPiece(chess.cells, x, y);
                        }
                        else
                        {
                            chess.moveSelected(chess.cells, my / 100, mx / 100);
                        }
                    }
                    if (mx >= 850 && mx <= 1024 && my >= 5 && my <= 55)
                    {
                        goto label;
                    }
                }
            }
        }
        window.draw(chess);
        window.display();
    }
    return 0;
}
