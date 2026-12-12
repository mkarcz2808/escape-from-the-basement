#include "Pocisk.h"

Pocisk::Pocisk(sf::Vector2f pozycjaStartowa, sf::Vector2f predkoscPocisku, int obrazeniaPocisku)
{
predkosc = predkoscPocisku;
obrazenia = obrazeniaPocisku;
ksztalt.setRadius(7.f);
ksztalt.setOrigin(7.f, 7.f);
ksztalt.setPosition(pozycjaStartowa);
ksztalt.setFillColor(sf::Color(120, 200, 255));
}

void Pocisk::aktualizuj(float dt)
{
    ksztalt.move(predkosc * dt); // droga = predkosc * czas klatki
}

bool Pocisk::czyTrafiaWSciane(const std::vector<Sciana>& sciany)
{
    // sprawdzamy po kolei kazda sciane z przekazanego wektora
    for (int i = 0; i < sciany.size(); i++)
    {
        if (pobierzGranice().intersects(sciany[i].pobierzGranice()))
            return true; // trafil w sciane - od razu przerywamy petle i zwracamy 1
    }
    return false; // przeszlismy cala petle bez kolizji, wiec pocisk leci dalej
}

void Pocisk::rysuj(sf::RenderTarget& target)
{
    target.draw(ksztalt);
}

sf::FloatRect Pocisk::pobierzGranice() const
{
    return ksztalt.getGlobalBounds();
}

bool Pocisk::czyTrafiaWPrzeciwnika(std::vector<Przeciwnik>& przeciwnicy)
{
    // sprawdzamy po kolei kazdego przeciwnika
    for (int i = 0; i < przeciwnicy.size(); i++)
    {
        if (ksztalt.getGlobalBounds().intersects(przeciwnicy[i].pobierzGranice()))
        {
            przeciwnicy[i].otrzymajObrazenia(obrazenia); // zadajemy obrazenia trafionemu wrogowi
            return true; // pocisk trafil, wiec trzeba go usunac w main
        }
    }
    return false;
}