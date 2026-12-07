#pragma once
#include <SFML/Graphics.hpp>
#include "Sciana.h"
#include "Pocisk.h"
#include <vector>

class Postac
{
private:
    sf::RectangleShape ksztalt;
    float szybkosc; 
    float szybkoscPocisku;
    float odstepStrzalu; // minimalny czas pomiedzy kolejnymi strzalami
    float licznikStrzalu; // licznik odliczajacy czas do mozliwosci kolejnego strzalu

public:
    Postac(float x, float y);
    void aktualizuj(float dt, const std::vector<Sciana>& sciany, std::vector<Pocisk>& pociski);
    void rysuj(sf::RenderTarget& target) const; 
};