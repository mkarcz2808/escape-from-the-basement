#include "Postac.h"

Postac::Postac(float x, float y)
{
    szybkosc = 260.f;
    szybkoscPocisku = 520.f;
    odstepStrzalu = 0.25f;
    licznikStrzalu = 0.f;
    ksztalt.setSize(sf::Vector2f(36.f, 36.f));
    ksztalt.setOrigin(18.f, 18.f);
    ksztalt.setPosition(x, y);
    ksztalt.setFillColor(sf::Color(235, 180, 150));
}

void Postac::aktualizuj(float dt, const std::vector<Sciana>& sciany, std::vector<Pocisk>& pociski) 
{
    licznikStrzalu -= dt; // odliczamy czas do kolejnego strzalu

    sf::Vector2f ruch(0.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) ruch.y -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S)) ruch.y += 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A)) ruch.x -= 1.f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D)) ruch.x += 1.f;

    ksztalt.move(ruch * szybkosc * dt);

    // sprawdzamy kolizje ze scianami - jak gracz w nie wejdzie, cofamy ostatni ruch
    for (int i = 0; i < sciany.size(); i++) 
    {
        if (ksztalt.getGlobalBounds().intersects(sciany[i].pobierzGranice()))
        {
            ksztalt.move(-ruch * szybkosc * dt);
            break;
        }
    }

    // else if sprawia, ze strzelamy tylko w 4 prostych kierunkach
    sf::Vector2f kierunekStrzalu(0.f, 0.f);
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))         kierunekStrzalu = sf::Vector2f(0.f, -1.f);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))  kierunekStrzalu = sf::Vector2f(0.f, 1.f);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))  kierunekStrzalu = sf::Vector2f(-1.f, 0.f);
    else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) kierunekStrzalu = sf::Vector2f(1.f, 0.f);

    // wystrzal tylko wtedy, gdy wcisnieto strzalke i minal juz cooldown
    if ((kierunekStrzalu.x != 0.f || kierunekStrzalu.y != 0.f) && licznikStrzalu <= 0.f) 
    {
        Pocisk nowyPocisk(ksztalt.getPosition(), kierunekStrzalu * szybkoscPocisku);
        pociski.push_back(nowyPocisk); // wrzucamy nowy pocisk do wektora w main
        licznikStrzalu = odstepStrzalu; // resetujemy licznik cooldownu
    }
}

void Postac::rysuj(sf::RenderTarget& target) const 
{
    target.draw(ksztalt);
}