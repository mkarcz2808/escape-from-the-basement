#include "Przeciwnik.h"
#include "Postac.h"

Przeciwnik::Przeciwnik(float x, float y, float szybkoscPrzeciwnika, int poczatkoweZycie, int obrazeniaPrzeciwnika)
{
    szybkosc = szybkoscPrzeciwnika;
    zycie = poczatkoweZycie;
    obrazenia = obrazeniaPrzeciwnika;
    ksztalt.setSize(sf::Vector2f(34.f, 34.f));
    ksztalt.setOrigin(17.f, 17.f);
    ksztalt.setPosition(x, y);
    ksztalt.setFillColor(sf::Color(190, 60, 60));
}

void Przeciwnik::aktualizuj(float dt, sf::Vector2f pozycjaGracza, const std::vector<Sciana>& sciany)
{
    sf::Vector2f kierunek = pozycjaGracza - ksztalt.getPosition(); // wektor od przeciwnika do gracza
    float dlugosc = std::sqrt(kierunek.x * kierunek.x + kierunek.y * kierunek.y);

    if (dlugosc > 0.f)
    {
        // zeby przeciwnik szedl ze stala predkoscia
        kierunek.x /= dlugosc;
        kierunek.y /= dlugosc;

        ksztalt.move(kierunek.x * szybkosc * dt, 0.f);
        for (int i = 0; i < sciany.size(); i++)
        {
            if (ksztalt.getGlobalBounds().intersects(sciany[i].pobierzGranice()))
            {
                ksztalt.move(-kierunek.x * szybkosc * dt, 0.f);
                break;
            }
        }
        
        ksztalt.move(0.f, kierunek.y * szybkosc * dt);
        for (int i = 0; i < sciany.size(); i++)
        {
            if (ksztalt.getGlobalBounds().intersects(sciany[i].pobierzGranice()))
            {
                ksztalt.move(0.f, -kierunek.y * szybkosc * dt);
                break;
            }
        }
    }
}

void Przeciwnik::otrzymajObrazenia(int obrazenia)
{
    zycie -= obrazenia;
}

bool Przeciwnik::czyZyje()
{
    return zycie > 0;
}

void Przeciwnik::rysuj(sf::RenderTarget& target)
{
    target.draw(ksztalt);
}

sf::FloatRect Przeciwnik::pobierzGranice() const
{
    return ksztalt.getGlobalBounds();
}

sf::Vector2f Przeciwnik::pobierzPozycje() const
{
    return ksztalt.getPosition();
}

int Przeciwnik::pobierzZycie() const
{
    return zycie;
}

float Przeciwnik::pobierzSzybkosc() const
{
    return szybkosc;
}

bool Przeciwnik::czyTrafiaWGracza(Postac& gracz)
{
    // sprawdzamy czy hitbox przeciwnika nachodzi na hitbox gracza
    if (ksztalt.getGlobalBounds().intersects(gracz.pobierzGranice()))
    {
        gracz.otrzymajObrazenia(obrazenia);
        return true;
    }
    return false;
}