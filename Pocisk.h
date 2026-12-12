#pragma once // zabezpieczenie przed wielokrotnym dolaczeniem tego samego pliku naglowkowego
#include <SFML/Graphics.hpp>
#include "Sciana.h"
#include "Przeciwnik.h"

class Pocisk 
{
private:
    sf::CircleShape ksztalt;
    sf::Vector2f predkosc; // wektor predkosci
    int obrazenia;

public:
    Pocisk(sf::Vector2f pozycjaStartowa, sf::Vector2f predkoscPociskun, int obrazeniaPocisku = 1);
    void aktualizuj(float dt);
    bool czyTrafiaWSciane(const std::vector<Sciana>& sciany);
    void rysuj(sf::RenderTarget& target);
    sf::FloatRect pobierzGranice() const;

    bool czyTrafiaWPrzeciwnika(std::vector<Przeciwnik>& przeciwnicy);
};