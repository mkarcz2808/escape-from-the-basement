#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include "Sciana.h"

class Postac; // zapowiedz klasy (pelny plik Postac.h w .cpp, zeby uniknac petli include)

class Przeciwnik
{
private:
    sf::RectangleShape ksztalt;
    float szybkosc;
    int zycie;
    
    int obrazenia; // ile HP zabiera graczowi po dotknieciu

public:
    Przeciwnik(float x, float y, float szybkoscPrzeciwnika, int poczatkoweZycie, int obrazeniaPrzeciwnika = 1);
    void aktualizuj(float dt, sf::Vector2f pozycjaGracza, const std::vector<Sciana>& sciany);
    void otrzymajObrazenia(int obrazenia);
    bool czyZyje();
    void rysuj(sf::RenderTarget& target);
    
    sf::FloatRect pobierzGranice() const;
    sf::Vector2f pobierzPozycje() const;
    int pobierzZycie() const;
    float pobierzSzybkosc() const;
    
    bool czyTrafiaWGracza(Postac& gracz);
};