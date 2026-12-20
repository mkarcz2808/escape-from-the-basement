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

    int zycie; // aktualne punkty zycia gracza
    float czasNietykalnosci; // ile sekund trwa ochrona po trafieniu
    float licznikNietykalnosci; // odlicza pozostaly czas nietykalnosci

public:
    Postac(float x, float y);
    void aktualizuj(float dt, const std::vector<Sciana>& sciany, std::vector<Pocisk>& pociski);
    void rysuj(sf::RenderTarget& target) const; 

    void otrzymajObrazenia(int obrazenia);
    sf::Vector2f pobierzPozycje() const;
    sf::FloatRect pobierzGranice() const;
    int pobierzZycie() const;
    bool czyZyje();

    void ustawPozycje(sf::Vector2f nowaPozycja);
    void ustawZycie(int noweZycie);
};