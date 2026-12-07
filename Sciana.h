#pragma once
#include <SFML/Graphics.hpp>

class Sciana 
{
private:
    sf::RectangleShape ksztalt;
public:
    Sciana(float x, float y, float szerokosc, float wysokosc);
    void rysuj(sf::RenderTarget& target);
    sf::FloatRect pobierzGranice() const;
};