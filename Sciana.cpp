#include "Sciana.h"

Sciana::Sciana(float x, float y, float szerokosc, float wysokosc)
{
    ksztalt.setPosition(x, y);
    ksztalt.setSize(sf::Vector2f(szerokosc, wysokosc));
    ksztalt.setFillColor(sf::Color(85, 80, 90));
}

void Sciana::rysuj(sf::RenderTarget& target)
{
    target.draw(ksztalt);
}

sf::FloatRect Sciana::pobierzGranice() const
{
    return ksztalt.getGlobalBounds(); // zwraca prostokat otaczajacy sciane (hitbox do sprawdzania kolizji)
}