#pragma once
#include <SFML/System/Vector2.hpp>
#include <string>
#include <vector>
#include "Postac.h"
#include "Przeciwnik.h"

struct PrzeciwnikData
{
    float x;
    float y;
    float szybkosc;
    int hp;
};

class StanGry
{
private:
    sf::Vector2f m_pozycjaGracza;
    int m_zycieGracza = 0;
    int m_wynik = 0;
    float m_odstepSpawnu = 2.4f;
    float m_licznikSpawnu = 2.4f;
    std::vector<PrzeciwnikData> m_przeciwnicy;

public:
    void capture(const Postac& gracz, const std::vector<Przeciwnik>& przeciwnicy, int wynik, float odstepSpawnu, float licznikSpawnu);
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void apply(Postac& gracz, std::vector<Przeciwnik>& przeciwnicy, int& wynik, float& odstepSpawnu, float& licznikSpawnu);
};