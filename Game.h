#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include "Sciana.h"
#include "Pocisk.h"
#include "Postac.h"
#include "Przeciwnik.h"

class Game
{
private:
    const float m_szerokoscOkna = 1000.f;
    const float m_wysokoscOkna = 700.f;
    const float m_gruboscSciany = 50.f;
    const float m_minimalnaOdlegloscOdGracza = 180.f;

    sf::RectangleShape m_podloga;
    std::vector<Sciana> m_sciany;
    Postac* m_gracz;
    std::vector<Pocisk> m_pociski;
    std::vector<Przeciwnik> m_przeciwnicy;
    std::vector<sf::Vector2f> m_punktySpawnu;

    int m_wynik;
    float m_odstepSpawnu;
    float m_licznikSpawnu;
    bool m_koniecGry;

    void spawnPrzeciwnika();

public:
    Game();

    void reset();
    void update(sf::Time dt);
    void render(sf::RenderTarget& target);

    bool czyKoniecGry() const;
    int pobierzWynik() const;
    int pobierzZycieGracza() const;

    bool zapiszGre(const std::string& nazwaPliku) const;
    bool wczytajGre(const std::string& nazwaPliku);
};